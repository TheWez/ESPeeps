# ESPeeps

*Little lives on little screens.* A pixel-art life simulator for the ESP32 Cheap Yellow Display. Version 4.0.4.

Inspired by *Little Computer People* on the Commodore 64, ESPeeps lets you peek inside a tiny home and get to know the pair who live there. Leave them to their routines or tap the screen to lend a hand.

[Offline browser game](ESPeeps.html) · [Board setup](#board-and-firmware) · [Expansion pack proposal](docs/Expansion-Plan.md)

Download the project and open ESPeeps.html locally to play. For a browser save tied to a file URL, keep the previous HTML filename and location when replacing the game. On the ESP32 the save paths and calibration remain unchanged.

You choose the names of the resident and her cat when they move into their three-storey flat. In this guide, we'll call them **Rosie** and **Socks**. A new game starts with £0, a camp bed, a laptop on a small desk, a fitted kitchen and a bathroom. The rest is yours to furnish.

Rosie wears her honey-blonde hair loose with a full fringe. She starts in a soft black dress and flats. Each arm follows the opposite leg as she walks, and her skirt settles as she stops. Socks is a black-and-white tuxedo cat with a white bib, paws and a white tail tip. [Watch the new walk](docs/ESPeeps-Walk.gif) or [see Rosie pet Socks](docs/Pip-and-Toast.gif).

## Building your own home

Tap the shop beside the clock, then **Build**. In the browser, press **B**. The game pauses while you try a layout. [Watch the editor in action](docs/ESPeeps-Build.gif).

1. Choose a fitting, partition or staircase. The green corners mark the selected piece. Tap its new position in the house. The arrows at the bottom move it one pixel at a time.
2. **Reset** restores the current piece to its saved position and colour. **Back** discards the preview. **Apply** confirms a free change. **Buy** confirms the preview and charges the displayed price. **Done** resumes play.
3. Pick **Wall Paint** to change any of the six rooms. Tap a room and a swatch. You can paint several rooms before you tap **Apply**. The first swatch restores that room’s original paint.

| Change | How it works |
| --- | --- |
| Stairs | Move either flight left or right on its floor or tap **Flip Direction**. Rosie and Socks use the new route, even during a climb. |
| Partitions | There is one divider per floor. Move it along the floor to resize the rooms. Furniture stays in place and belongs to whichever room now surrounds it. |
| Kitchen | Move the fridge, cupboard and cooker unit, or dining table to any floor. Tap the fridge for orange juice. Tap the cupboards or table for a meal. |
| Bathroom | Place the shower, toilet, sink and mirror independently. The mirror can go over the sink. Tap the mirror or wardrobe to change clothes. |
| Wardrobe | Move or recolour the wardrobe from **Build**. The **Style** shortcut stays available wherever you put it. |

The house has three fixed floors. The stairs and partitions stay on their own floors. Fittings need a clear space, so move a piece to another floor temporarily if the room is crowded. You can move the kitchen cupboards and cooker together as one piece.

**One £20 shift** buys a £6 fridge finish and a £10 cupboard finish, with £4 left. Try a rose retro fridge, a twin-door model, glass cupboard fronts or drawers with brass pulls. Each paid finish stays unlocked for that fitting. Moving pieces, changing wall colours and recolouring the other fixtures are free.

## Naming the household

The [Welcome Home screen](docs/ESPeeps-Names.png) appears when you first play or bring in a save without names. The clock and needs pause while you choose names.

1. Tap **Resident** and type a name on the letter keys. The first letter replaces the highlighted name. Tap **Cat** and do the same. Use up to 11 letters, spaces or hyphens per name. Start and end with a letter. The pink arrow removes the last character.
2. Tap **Start** to save both names and enter the flat. You can accept the suggested names as they are. **Reset** restores both suggestions.
3. To rename either one later, tap the small portrait beside the status text, then **Save** or **Cancel**. Tapping the character inside the apartment still makes her wave.

In the browser, you can also type with the physical keyboard. **Tab** switches fields, **Backspace** removes a character and **Enter** confirms both names. **Esc** resets the suggestions on first launch or cancels a later edit.

## Shopping for outfits

Tap the wardrobe to the right of the starter bed. You can also choose **More → Style**, tap the fitted bathroom mirror or select **Style** along the bottom of the furniture catalogue.

Tap a thumbnail or an arrow to try something on. **Turn** switches between the front and side views. Browsing pauses the game. **Buy + Wear** spends the displayed price from the same balance used to furnish the flat and dresses the resident immediately. The outfit stays in the wardrobe. Choose **Wear** to switch to any owned outfit for free. **Home** or **Shop** in the top left leaves the preview without buying. **Go to Work** starts or resumes a shift when you are short of money.

| Outfit | Look | Cost |
| --- | --- | ---: |
| Midnight | Black dress and flats | Included |
| Boardwalk | Striped top, denim shorts and trainers | £8 |
| Buttercup | Yellow floral dress | £12 |
| Book Club | Red cardigan, checked skirt and boots | £16 |
| Gardener | Green dungarees over cream sleeves | £20 |
| Moonbeam | Lilac pyjamas and slippers | £24 |
| Rainy Day | Orange raincoat and red wellies | £28 |
| Starlight | Purple party dress with gold trim | £40 |

One starter shift earns £20. That covers both Boardwalk and Buttercup. [Watch the fitting room](docs/ESPeeps-Wardrobe.gif).

## Following the cat

The cat starts beside the resident or on its own bed. It explores the flat, takes the stairs, stops for a look around and curls up for naps. Tap the cat or choose **More → Pet Cat**. It waits where the two can meet, finishing a flight first if necessary. Tap an empty cat pad, basket or tower to send it there. A newly placed bed also attracts the cat. The cat moves independently of the resident and needs no instructions to keep exploring.

[Watch the cat cross all three floors](docs/ESPeeps-Cat.gif). The preview shortens a stop in the kitchen.

## Trying the stairs

Tap either staircase to have Rosie walk to the other end. Tap the same stairs during the climb to turn her around on the current step. To watch a full trip from the lounge to the bedroom, tap **More** and then **View**. Rosie will stand at the window. Use the clock at 1× speed for the clearest view.

The side view uses foreground occlusion. Rosie passes behind the dividing walls, the edges of the floors, the dining table and the upstairs landing rail. She crosses in front of a staircase on a level walk and moves behind its handrail when she starts climbing. Every flight has 12 steps and takes 2.4 seconds at normal speed.

## Your first two shifts

1. Tap **Work** in the top right, or tap the laptop. Rosie goes to her desk. Once she's seated, four £5 payments make up a shift. Tap **Stop** to leave early and keep completed payments.
2. A shift takes one real minute at normal speed. Tap the **clock** for triple speed and the arrows turn green. At triple speed a shift takes 20 seconds, plus the walk to her desk.
3. Tap the **shop beside the clock** or a clear spot in the lounge. Pick the £20 **Lovebird** loveseat in the first row. Tap the room where it should go, choose a colour, then tap **Buy**.
4. Work another shift. Try the £14 **Tube TV** in the same room and the £6 **Cactus** from Plants and lights. Tap the TV and Rosie will sit on her sofa to watch.

Rosie manages her own meals and needs while you’re away. Pantry meals and orange juice are free. Only you can send her to work or spend her money.

## Making the flat your own

The shop pauses the clock and all needs. Use the arrows under **Furnish** to browse six sections. The catalogue has 36 designs, including the bed and laptop you start with. Pink prices are above your budget. Preview any item for free. If you need more money, **Work** returns Rosie to her desk without making a purchase.

| Section | What you can do |
| --- | --- |
| Lounge | Choose a chair or sofa to rest faster. Add a TV for shows and games. |
| Study | Choose a book cart or shelves to unlock reading. Better desks raise pay and reduce the comfort lost at work. |
| Bedroom | Pick a better bed to recover energy faster. Give Socks a pad, basket or tower. |
| Plants and lights | Pick plants, a mushroom lamp or a standing lamp. Tap a plant at home to water it. Blooms last one game day. |
| Rugs and art | Lay rugs under furniture. Tap the wall to hang a landscape, wave or sunset. |
| Wall decor | Try fairy lights, a working clock, a ledge, bunting, a mirror or a neon heart. |

- **Place** a design in the bedroom, studio, kitchen, bathroom, lounge or hall. Tap a spot and it snaps to the closest clear span in that room. The arrows below the colours nudge it left or right. Fittings can move in **Build**. Use clear spaces in the kitchen or bathroom for ordinary furniture too.
- **Arrange** lets you tap any placed piece, switch its colour, move it or put it in storage. If an item is hard to select, choose its card in the catalogue. **Back** cancels the preview. **Exit** returns home.
- **Store** keeps an item in the catalogue. Tap a stored design and **Place** to put it back for free. Each design can be bought once. One seat, TV, bookcase, desk, bed and cat bed can be active at a time. Replacing one stores the previous model. Rosie always keeps a bed and desk out.
- **Paint** lets you select a room and one of six free wall colours. You can paint several rooms before tapping **Apply**. **Undo** restores the colours from before this visit.

## Looking after your resident

Tap **Juice**, tap the fridge or press **2** in the browser. Rosie [opens the fridge and sips orange juice](docs/ESPeeps-Juice.gif) through a red straw. When she gets thirsty on her own, she goes to the fridge wherever you’ve put it. The bathroom sink is decorative.

Tap **Toilet** or the toilet in the flat. Rosie pulls a brass cord to lower a [privacy blind](docs/ESPeeps-Blind.gif) over the whole room. It rolls up again before she leaves. If you move the toilet or a partition, the blind adjusts to fit the new room. The preview shortens the wait while the blind is closed. The shower keeps its own curtain.

Fuller bars are better. Tap **Eat**, **Juice**, **Toilet**, **Shower**, **Sleep**, **Rest**, **Play** or **Call**. Rest uses the bed until you get a chair or sofa. Play uses the laptop until you place a TV, at which point the button changes to **TV**. A seated viewing position requires a seat in the same room.

Tap **More** to read, play, pet Socks, water plants or look out of the window. A gold plus opens the catalogue for a missing item. Tap **Needs** to return. Tap Rosie to say hello. Tap furniture to use it. You can redirect her even when she’s on the stairs.

Rosie earns £20 per game hour at her laptop. Every three books she finishes raises that rate by £4, up to nine books. The Home Office adds £4 and the Dual Pro adds £8 to the base rate, for a maximum of £40 per hour. The current pay and book count appear under **More**.

## Playing and saving

Open `ESPeeps.html` in a browser to play offline. A refresh picks up an updated copy. **1–8** select needs, **W** starts or stops work, **R** reads, **M** opens More and **S** opens or exits the shop. **C** opens the wardrobe. **B** opens Build. Use the arrow keys to browse, **T** to turn and **Enter** to activate the bottom-right button. **Esc** goes back in the editor. **Space** pauses and **F** toggles fullscreen. The browser and display have separate local saves.

One day takes 24 minutes at normal speed or eight at triple speed. Neither game simulates time offline. Rosie greets you downstairs on restart. Ongoing activities end when the game closes.

Version 4.0 imports version 3 progress, names, purchases, outfits and room colours. If furniture overlaps a new fixture or stair, the game looks for another clear space and stores any spare pieces that cannot fit. They remain owned. Keep the same microSD card in the display during the upgrade. Earlier firmware cannot read the new layout record. The browser imports the earlier save into a separate version 4 key when the page is opened at the same location.

On upgrade from version 2, the home starts clear. Rosie keeps her clock, day, needs, money and book count. Fairy lights, the rug, cat bed and desk chair carry over as stored lights, a woven rug, a basket and the Home Office. The old save stays separate. A version 1 save carries over its clock and four needs.

### Saving on the display

After startup or the first naming screen, a message shows **SAVES ON SD** or **SAVES ON FLASH**. The board tries the microSD slot at startup and when writing a changed game. Use a writable FAT16, FAT32 or exFAT card. ESPeeps never formats a card.

- Routine progress saves every **ten real minutes** at either speed. The game keeps hunger, hygiene, mood, books, flower timers and other everyday changes in RAM between saves. Cutting power can lose up to ten minutes of these changes.
- Layout edits, name changes, furniture, finish and clothing purchases, outfit changes, moves, storage and paint changes save when confirmed. The cat’s position and movements stay in memory and never trigger writes. Cancelling a preview or confirming an identical layout does not trigger a write.
- A pay instalment on its own does not trigger a write. When the shift finishes, or you interrupt it after a payment, the game saves the earned pay. Finish the shift or tap **Stop** before disconnecting power.
- The browser keeps a separate local save. It saves edits, on leaving the page and every 20 seconds when local storage is available.

The board uses two files, `/WLIGHT/PIP-A.SAV` and `/WLIGHT/PIP-B.SAV`. Each save replaces the older copy, then reads it back and checks its contents and checksum. Leave both files on the card. If the card is missing, unreadable, full or fails verification, the firmware tries internal flash. If both media fail, it displays **SAVE FAILED** and retries after 30 seconds.

While SD saving works, routine game saves go only to the card. Flash keeps its last checkpoint, if there is one. **Keep the same card inserted when you start up** to resume the latest SD progress. With the display off, removing the card and starting without it restores the last flash checkpoint or starts a new game if there is none. If that happens by accident, power down and reinsert the card before making changes. Continuing to play and saving to flash starts a new generation, which takes priority over earlier card progress. The screen’s calibration and rotation settings always live in flash.

Only insert or remove the card with the board powered off. On first startup with a blank supported card, the game copies the current flash save to it. The serial command `sdinfo` checks card communication and volume type. `status` shows the last save location, writes since boot, last write reason, generation, revision and checksum. `save` requests an immediate checkpoint. Unchanged saves are skipped.

## Updating the display

On Windows, connect the 2.8-inch dual-USB Cheap Yellow Display with its USB data cable. Close serial monitors and run **Update ESPeeps.cmd** from the extracted ESPeeps folder. This replaces the game application and leaves the saved data and touch calibration in place. Keep the cable connected until verification finishes.

The updater uses the installed Python 3.14, pyserial and esptool 5. It checks the firmware checksum, looks for one CH340 USB serial device and expects the running portrait game, the matching display ID and all 480 sample pixels. It saves your progress, flashes only the application at `0x10000`, then checks the running game and display again. It stops before writing if the initial checks fail.

Briefly press **BOOT** on the running display to rotate the picture and touch controls 180°. To calibrate touch, hold **BOOT** for about two seconds, release and tap each gold cross in turn. Lift your finger or stylus between touches. A short press cancels calibration.

## Board and firmware

Built for a 2.8-inch dual-USB Cheap Yellow Display with a 4 MB ESP32, a 240 × 320 ST7789 display in portrait and an XPT2046 resistive touch controller. Versions 3.3, 4.0, 4.0.1, 4.0.2 and 4.0.3 were checked on COM7. That display reported ID `85 85 52` and power mode `9C`.

| Device | Pins |
| --- | --- |
| LCD on HSPI | Clock 14, MOSI 13, MISO 12, CS 15, DC 2, backlight 21 |
| Touch on VSPI | Clock 25, MOSI 32, MISO 39, CS 33, IRQ 36 |
| microSD on VSPI | Clock 18, MOSI 23, MISO 19, CS 5 |
| BOOT | GPIO 0 |

The ESP32 switches VSPI between the touch and microSD pins with both devices deselected. The firmware enables SD command and data checksums with `USE_SD_CRC=2`.

Since version 4.0.1 the firmware has selected RGB order for this panel with inversion off. The renderer still supplies RGB565. Both portrait orientations keep bit 3 of `MADCTL` clear, as described in the [ST7789V datasheet, section 9.1.28](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf#page=212). The [CYD pin guide](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/blob/main/PINS.md) and [board revision notes](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/blob/main/cyd.md) cover other variants.

### Rebuild from source

Use PlatformIO Core in this folder. The project pins Espressif 32 at 6.12.0 and uses [SdFat 2.3.1](https://github.com/greiman/SdFat) alongside Arduino’s SPI and Preferences libraries. The house and its fittings are drawn directly by the game.

```powershell
pio run
```

The following command replaces the firmware on the selected board. Adjust COM7 if Windows has assigned a different port. Close other serial monitors before flashing.

```powershell
pio run -t upload --upload-port COM7
```

If a Windows compiler reports a CreateProcess error, use a short local project and PlatformIO cache path. On the test computer, the Windows short path for the cache resolved this.

### Manual installation on a matching board

For a full installation without a compiler, run the following in the project directory with esptool 5 installed. Confirm the port first. This writes the bootloader, partition table, OTA selection and app. It replaces whatever firmware is on the board.

```powershell
py -3.14 -m esptool --chip esp32 --port COM7 --baud 460800 write-flash --flash-mode dio --flash-freq 40m --flash-size 4MB 0x1000 firmware/bootloader.bin 0x8000 firmware/partitions.bin 0xe000 firmware/boot_app0.bin 0x10000 firmware/ESPeeps.bin
```

### Serial controls

At 115200 baud, send an action followed by a newline. While choosing names, `status` reports `naming=1` for the resident and `naming=2` for the cat. Finish this screen before sending activity commands. Use `tap 14 244` to reopen it from the home view. The supported actions are `eat`, `drink` (or `juice`), `toilet`, `shower`, `sleep`, `rest`, `tv`, `call`, `work`, `read`, `play`, `pet`, `water`, `window`, `hello` and `stroll`. The command `tap 205 10` simulates a tap on Work. To try the two staircases, use `tap 76 202` for the lower flight and `tap 147 132` for the upper one.

- `status` reports the activity, position, clock, eight needs in tenths of a percent, money, books, lifetime earnings, speed and performance.
- `check` compares 480 RGB565 samples read from the display controller with the rendered scene.
- `shop` opens the catalogue, `wardrobe` opens the outfit screen from home and `home` returns to the flat. Use `tap X Y` to control the editor with screen coordinates.
- `sdinfo` checks the card and its filesystem without writing a save.
- `save`, `rotate`, `calibrate` and `cancel` handle storage, orientation and touch alignment.

## How to change the game

- `src/saves.h` handles the save schedule, checksums and recovery. `src/storage.h` implements SD and flash access. To test the save logic on a desktop, compile `tools/test-saves.cpp`, `src/game.cpp`, `src/cat.cpp`, `src/building.cpp` and `src/shop.cpp` together with a C++11 compiler and run the resulting executable.
- `src/welcome.cpp` draws the two name fields, mini portraits and alphabet keyboard. The name editing and validation logic is in `src/game.cpp`.
- `src/game.cpp` defines destinations, timing, needs, decision making and stair travel.
- `src/stairs.h` maps the treads and landings. `src/layers.cpp` draws the railings and restores foreground pixels from a 44 × 8 strip under each character. The temporary strip needs 704 bytes. `src/resident.cpp` anchors each supporting foot and moves the other foot between steps.
- `src/wardrobe.cpp` draws the fitting room, thumbnails and bedroom wardrobe. `src/resident.cpp` shares the same outfit artwork between the mirror and the flat. `src/cat.cpp` handles independent travel, meeting points and naps.
- `src/shop.cpp` defines designs, prices, collision checks and placement. `src/furniture.cpp` draws the pieces and `src/catalogue.cpp` displays the shop and decorating controls.
- `src/resident.cpp` draws the resident, the cat and activity props. `src/hud.cpp` draws the pixel font, controls and thought bubbles.
- `src/scene.cpp` composites each strip. `src/house.cpp` draws the fixtures, skyline, lighting and wall finishes. `src/building.cpp` checks the layout, prices finishes and updates destinations. `src/build-ui.cpp` draws the Build menu. `src/panel.cpp` handles the two SPI buses. It sends only changed 16 × 8 tiles. A 3.75 KiB strip holds the composite image, and the firmware caches the current background in heap memory when available.
- Rebuild the offline page with Node.js and Zig 0.14.1 on PATH or set the `ZIG` environment variable to its executable. Run `node tools/build-web.cjs` and then `node tools/test.cjs`. The tests cover all 36 designs, save migration, eight needs, pay, room colours, interrupted activities, a week each in bare and furnished homes and 1,200 random edits.

### Build history

Version 4.0.4 introduces the ESPeeps name and reads earlier saves. The hardware results below describe the previous 4.0.3 build.

The 415,904-byte ESP32 firmware passed checksum and validation hash checks. The upgrade to 4.0.3 preserved the SD checkpoint, verified by its matching checksum before and after installation. The display reported `MADCTL=00` in the normal orientation. On COM7 all 480 screen memory samples matched while the fridge was open, during a sip and after Rosie finished her drink. The thirst bar reached 100% and her balance stayed the same. The colour order also applies after rotating the display. To check the physical colours, look for the gold balance at the top of the screen, the red shop awning and the blue computer screen.

The host tests imported simulated 228-byte, 252-byte and 256-byte checkpoints, rejected damaged saves and verified outfit ownership, the chosen outfit, names and money through SD and flash fallback using the new 288-byte record. A day of autonomous play produced 144 routine saves at each speed.

The offline game uses the same C++ simulation and RGB565 renderer via WebAssembly. Tests checked fridge taps, automatic drinks, the changing juice level and door movement for all six finishes on three floors. Tests also checked that the blind covers the whole room on all three floors, leaves adjacent rooms visible and clears if you redirect Rosie. The tests covered every outfit, free changes, preview cancellation, saving, tapping a moving cat, stair travel in both directions, foreground occlusion, six browser sizes, 420 random layout changes, moving stairs during climbs, finish purchases, foot contact, alternating arms and the furniture catalogue. [Stairs](docs/ESPeeps-Stairs.gif) shows both flights in motion. [Furnishing the flat](docs/ESPeeps.gif) shows two shortened shifts, shopping and a furnished lounge.

## Credits

TheWez credits GPT-6.3 Astra with helping to create ESPeeps.
