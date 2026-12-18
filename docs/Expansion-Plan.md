# ESPeeps • Expansion packs on the Cheap Yellow Display

**Design proposal for the 4.0.3 game.** The installed version keeps its base game in flash and uses the microSD card for saves. The loader and example format below are proposals. Version 4.0.3 does not read packs.

## The first pack

A good first pack would let someone draw a set of framed prints and put them in the existing shop. A print exercises browsing, money, placement, saving, removal and reinstallation without needing new character poses. Rugs and colourways could follow. An interactive chair would also need a seat position and direction so Pip can sit convincingly.

1. The creator draws a small PNG with transparency and fills in a short description. An offline editor could generate the description for them.
2. A desktop tool previews the art at the actual screen resolution, checks names and sizes, and converts it to a compact file such as `COAST.WLP`. Creators only need to share that file.
3. The player copies the file into `/WLIGHT/PACKS/` with the CYD powered off and the card in a reader. At startup the game lists the pack in the shop. The existing save files stay in `/WLIGHT/`.
4. The player buys and hangs the print using the existing controls. Removing the pack leaves the saved purchase intact. With the same save loaded, reinstalling it restores the artwork.

### Example creator file

This is an illustration of what a person would edit before packing. The ESP32 would read the converted file.

```json
{
  "format": 1,
  "id": "harbour.coast",
  "title": "COAST",
  "version": 1,
  "items": [
    {
      "id": "low-tide",
      "type": "print",
      "name": "LOW TIDE",
      "price": 8,
      "image": "low-tide.png"
    }
  ]
}
```

Keep the pack and item IDs stable when renaming a design. The pair `harbour.coast/low-tide` would identify this picture even if the user renames the file or copies packs in a different order.

## What goes where

| Location | Contents | Why |
| --- | --- | --- |
| Application flash | Simulation, graphics code, characters, base furniture, essential fixtures and actions | A complete game runs without any packs. |
| Internal storage | Calibration, rotation and the existing fallback save | Preserve the current save policy. |
| SD card | Optional packs, two alternating game saves and, if needed, separate versioned pack records | Players can exchange content without replacing the game. |
| RAM | Small catalogue index, current shop page and visible art | Keep reads out of the animation loop. |

The packaged 4 MB flash layout has two 1,280 KiB application slots. The 415,904-byte firmware image leaves **894,816 bytes** in the first slot. The second slot can serve future updates. Another 1,408 KiB is labelled `spiffs` and is unused by the current game code. Its contents on the physical board have not been inspected. Leave the [partition table](https://docs.espressif.com/projects/esp-idf/en/release-v4.4/esp32/api-guides/partition-tables.html) alone for now. A future asset partition would require its own installation and update process.

## Measurements

| Test | Result | Implication |
| --- | --- | --- |
| 96 COM7 samples over about 24 seconds, mainly reading and idle | Median draw 16.30 ms, 95th percentile 17.41 ms, slowest sample 17.91 ms | The game targets one update every 50 ms. These measure drawing, excluding save delays and other work. |
| Internal heap reported at each sample | 234,356 bytes free | Before choosing a cache size, log the minimum and [largest free block](https://docs.espressif.com/projects/esp-idf/en/release-v4.4/esp32/api-reference/system/mem_alloc.html) for byte-addressable RAM through shop, save and load operations. |
| Two offline runs of 2,400 frames each with the 4.0.3 renderer | Starter flat averaged 10.82 changed tiles. Furnished flat averaged 10.03. Each screen has 600 tiles. | The display driver already transmits only changed tiles. It still draws and hashes the whole scene. |
| Lossless compression of the wall and window cache in 34 combinations of light and paint | 99,840 bytes raw, 27,851–36,742 bytes compressed | A candidate to free roughly 62–70 KiB before overhead. Benchmark decoding on the CYD before adopting it. |
| 36 shop previews in all six colours, verified pixel by pixel | 449,760 bytes as 216 cropped RGB565 images, 30,461 bytes as shared pixel indices and palettes | A similarly sized art pack could fit in a modest cache. These are preview pixels only, excluding metadata and animation. The built-in furniture already uses drawing code. |

The offline tests used the game's own renderer. The tile comparisons included juice, toilet, work, sleep, petting the cat and meals. The cache test encoded runs and literal RGB565 values independently per eight-row strip. It used 17 times of day and two paint schemes in the starter layout. The art test reserved index zero for transparency. 27 designs fit four bits per pixel and nine needed eight bits. The colours for each index were stored separately for all six finishes. Every tested reconstruction matched the original.

## Implementation order

1. **Keep save compatibility.** The [current save](../src/game.h) has 36 furniture slots and fixed outfit ownership bits. Keep their meaning unchanged. Add a versioned extension keyed by pack and item ID, containing ownership, position, colour and dimensions. Keep unavailable items recoverable, reserve their placement and show an unobtrusive placeholder. If the card itself is absent, the current firmware can only load its last internal checkpoint.
2. **Load data in bounded amounts.** Give each file a format version, compact item directory, size limits and checksum. Check dimensions, offsets, palette indices, duplicate IDs and decoded lengths before use. Skip unsupported or damaged packs independently. Start with built-in actions and graphics defined by data. Leave executable scripts out of the first format.
3. **Keep touch responsive.** The [panel driver](../src/panel.cpp) switches VSPI between SD and touch on different pins. Use one owner for both. Read the directory in batches, then cache visible items and a page of previews. Keep the card closed between batches under the current driver. Avoid reads inside drawing functions.
4. **Optimise only the expensive work.** Start by skipping unchanged eight-row strips before rendering. Include old and new character positions, bubbles, the cat, animated furniture, the clock and all moving overlays. Invalidate the scene for lighting, layout, page and rotation changes. Compare every resulting pixel to the full redraw path while testing. Keep raw strips or regenerate them if compression costs too much time.
5. **Use Core 0 when measurements justify it.** The [game loop](../src/main.cpp) runs on Core 1 in this build. The [Arduino runtime](https://github.com/espressif/arduino-esp32/blob/2.0.17/cores/esp32/main.cpp) launches it through FreeRTOS. A low-priority [worker task](https://docs.espressif.com/projects/esp-idf/en/release-v4.4/esp32/api-guides/freertos-smp.html) could verify and decompress queued blocks already in RAM. Keep live game state, touch, card operations and drawing under one owner. The classic ESP32's [ULP coprocessor](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/ulp.html) is suited to low-power monitoring and wake-up duties.

Before shipping, test a missing card, a corrupt pack, duplicate IDs, a removed and reinstalled pack, a renamed file, an old save, an interrupted save and a full cache. Time both loading and touch response on the physical CYD.
