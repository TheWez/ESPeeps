"""Guarded in-place upgrade for a CYD already running ESPeeps portrait."""
from pathlib import Path
import hashlib
import re
import subprocess
import sys
import time

import serial
from serial.tools import list_ports

APP = Path(__file__).resolve().parents[1] / "firmware" / "ESPeeps.bin"
SHA256 = "80e4b18ca94a3806fb9a8c5ce66bd00a1df0510404fc3f989ac41d907f7261b5"


def board_port():
    found = [p.device for p in list_ports.comports() if (p.vid, p.pid) == (0x1A86, 0x7523)]
    if not found:
        raise RuntimeError("No CH340 display found. Connect the CYD with its USB data cable and try again.")
    if len(found) != 1:
        raise RuntimeError("Multiple CH340 devices found. Leave only the ESPeeps display connected.")
    return found[0]


def query(port, save=False):
    with serial.Serial(port=None, baudrate=115200, timeout=0.10, write_timeout=1) as link:
        link.dtr = False
        link.rts = False
        link.port = port
        link.open()
        response = ""
        for attempt in range(4):
            link.write(b"\nstatus\n")
            end = time.monotonic() + 0.8
            while time.monotonic() < end:
                response += link.readline().decode("ascii", "replace")
            if re.search(r"(?:Windowlight|ESPeeps) tick=\d+ goal=\w+ .* money=\d+ books=\d+ ", response):
                break
        else:
            raise RuntimeError("No portrait ESPeeps status received on " + port + ". Check the cable and close other serial monitors.")
        link.write(b"check\n")
        end = time.monotonic() + 3
        while time.monotonic() < end and "RAMRD 480/480" not in response:
            response += link.readline().decode("ascii", "replace")
        print(response.strip())
        if "LCD ID 85 85 52" not in response or "RAMRD 480/480" not in response:
            raise RuntimeError("Expected the dual-USB display and 480 matching screen samples.")
        if save:
            link.write(b"save\n")
            # An absent card can take a few seconds to time out before
            # flash fallback. Let the board finish before resetting it.
            journal = " save=" in response
            deadline = time.monotonic() + (12 if journal else 0.6)
            while time.monotonic() < deadline:
                item = link.readline().decode("ascii", "replace").strip()
                if "save failed" in item.lower():
                    raise RuntimeError("ESPeeps reported a save error. Update cancelled.")
                if re.fullmatch(r"Saved (?:SD|FLASH) crc=[0-9a-fA-F]{8}", item):
                    print(item)
                    break
            else:
                if journal:
                    raise RuntimeError("The game did not confirm the save. Update cancelled.")
        return response


def main(install=False):
    if hashlib.sha256(APP.read_bytes()).hexdigest() != SHA256:
        raise RuntimeError("Firmware differs from the supplied build. Extract a clean copy.")
    print("ESPeeps 4.0.4 - Project rename. Firmware checksum OK.")
    port = board_port()
    print("Looking for ESPeeps on " + port)
    query(port, save=install)
    if not install:
        print("Probe complete. No firmware written.")
        return
    if board_port() != port:
        raise RuntimeError("The serial port changed. Reconnect the display and try again.")
    print("Writing only the application. Leave the USB cable connected.", flush=True)
    subprocess.run([sys.executable, "-m", "esptool", "--chip", "esp32", "--port", port,
                    "--baud", "460800", "write-flash", "0x10000", str(APP)], check=True)
    time.sleep(1.6)
    status = query(port)
    if " build=4.0.4 " not in status or "ESPeeps tick=" not in status:
        raise RuntimeError("The write finished but the new game did not report its status.")
    if not re.search(r"MADCTL=(?:00|C0) ", status):
        raise RuntimeError("Expected RGB colour order after the upgrade.")
    print("ESPeeps 4.0.4 installed. The game is running and all 480 screen samples match.")


if __name__ == "__main__":
    try:
        main("--install" in sys.argv[1:])
    except (OSError, RuntimeError, subprocess.CalledProcessError) as error:
        print("Update stopped.", error)
        sys.exit(1)
