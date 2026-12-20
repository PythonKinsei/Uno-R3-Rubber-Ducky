# Arduino Uno R3 as a USB Keyboard

Turns a genuine Arduino Uno R3 (the kind with an **ATmega16U2** USB chip, not a CH340 clone) into a USB HID keyboard that runs a small automation once per plug-in.

## Youtube tutorial 

https://youtu.be/jkv-4oQs1-M

## Downloads

Before you start, get these:

1. **FLIP** (Microchip's USB DFU programming tool) — download the installer from [Microchip's FLIP page](https://www.microchip.com/en-us/development-tool/flip). Choose the version **"with JRE"** (Java Runtime Environment bundled in), since the plain version is more likely to hit the `atlisbusbdfu.dll not found` error described below.
2. The two `.hex` files from this repo:
   - `Arduino-usbserial-uno.hex` — restores normal serial/upload mode
   - `Arduino-keyboard-0.3.hex` — the keyboard firmware for the 16U2
3. The Arduino sketch file from this repo (the `.ino` file), to upload in step 2 of Setup below.

Run the FLIP installer and leave FLIP closed until you reach the flashing steps.

### Checking the board is connected properly (DFU mode)

After shorting the DFU pins (see Setup, step 1.3):
- **Windows:** open Device Manager. You should see a device called **ATmega16U2 DFU** with no yellow warning triangle next to it. If it's missing entirely, the short didn't register — unplug the Uno, replug it, and try the short again.
- **In FLIP:** `Device > Select > ATmega16U2`, then `Settings > Communication > USB > Open`. If FLIP connects, the status bar changes from "Comm: Off" to show USB and the chip name appears. "Comm: Off" on its own just means it hasn't been opened yet — it's not an error until you've tried Open and it still won't connect.

### If Windows can't find a driver for the board

This shows up as "Windows doesn't have drivers for this device" or a yellow warning icon in Device Manager over the DFU device. Two fixes:

**Try first — FLIP's own driver:**
1. With the board still in DFU mode, open Device Manager and find the unrecognized device (usually under "Other devices").
2. Right-click it → **Update driver** → **Browse my computer for drivers**.
3. Browse to the FLIP install folder, e.g. `C:\Program Files (x86)\Atmel\Flip 3.4.7\usb\`, and tick "Include subfolders".
4. If Windows warns it can't verify the publisher, choose **Install this driver software anyway**.

**If that's blocked or fails — use Zadig:**
1. Download [Zadig](https://zadig.akeo.io/) (no install needed, just run it).
2. With the board in DFU mode, open Zadig and go to `Options > List All Devices`.
3. Select the **ATmega16U2** entry (or "Unknown device" with ID `03EB 2FEF`).
4. Set the driver box to **libusb-win32** and click **Install Driver**.
5. Note: a libusb-win32 driver works with `dfu-programmer`, not FLIP. If you go this route, flash using `dfu-programmer` commands (see Troubleshooting) instead of FLIP's UI.

## What it does

On power-up, after a short delay for Windows to detect the keyboard, it:
1. Opens the Windows **Run** dialog (`Win + R`)
2. Launches **Command Prompt** (`cmd`)
3. Runs `start <url>` to open a link in the default browser

Edit the URL in the sketch to change what it opens.

## Requirements

- Arduino Uno R3 with an **ATmega16U2** chip near the USB port (check the small square chip's markings — this won't work on boards with a CH340)
- Arduino IDE
- [FLIP](https://www.microchip.com/en-us/development-tool/flip) (Microchip's USB DFU programmer for AVR chips) — "with JRE" version recommended to avoid DLL issues
- The two `.hex` files in this repo:
  - `Arduino-usbserial-uno.hex` — restores normal serial/upload mode
  - `Arduino-keyboard-0.3.hex` — the keyboard firmware for the 16U2

## ⚠️ Before you start

- This reflashes the Uno's secondary USB chip. It's reversible (see step 3), but back up the restore `.hex` file before doing anything.
- Once the keyboard firmware is flashed, the Arduino IDE **cannot** upload to the board until the serial firmware is restored.
- Only run this on your own computer. It types keystrokes automatically the moment it's plugged in, with no prompt or confirmation.

## Setup

### 1. Restore serial mode (first time only, if not already in this mode)

1. Plug in the Uno.
2. Find the small 2x3 pin header **next to the USB socket** (not the one in the middle of the board).
3. Short the two pins **closest to the USB connector** (RESET + GND) with a jumper wire for about a second, then remove it.
4. Check Device Manager shows **ATmega16U2 DFU** with no driver warning.
5. Open **FLIP**: `Device > Select > ATmega16U2`.
6. `Settings > Communication > USB > Open`.
7. `File > Load HEX File` → select `Arduino-usbserial-uno.hex`.
8. Tick **Erase**, **Program**, **Verify** → press **Run**.
9. Tick **Start Application** → press it.
10. Unplug and replug the Uno.

### 2. Upload the sketch

1. Open the sketch file in the Arduino IDE.
2. `Tools > Board > Arduino Uno`.
3. `Tools > Port` → select the Uno's COM port.
4. Click **Upload**.

### 3. Flash the keyboard firmware

1. Short the DFU pins again (same spot as step 1.3).
2. In FLIP: `File > Load HEX File` → select `Arduino-keyboard-0.3.hex`.
3. Tick **Erase**, **Program**, **Verify** → press **Run**.
4. Tick **Start Application** → press it.
5. Unplug and replug the Uno. The sketch will run automatically.

### Reverting to a normal Arduino

Repeat step 1 (short the pins → flash `Arduino-usbserial-uno.hex` in FLIP → Start Application → replug) any time you want to upload a different sketch.

## Troubleshooting

| Problem | Likely cause |
|---|---|
| FLIP says `atlisbusbdfu.dll not found` | 32/64-bit Java mismatch — reinstall the "with JRE" build of FLIP, or use `dfu-programmer` instead |
| Windows says driver not found | Install the driver manually via Device Manager → point to FLIP's `usb` folder, or use [Zadig](https://zadig.akeo.io/) with `libusb-win32` |
| FLIP shows "Comm: Off" | Not connected yet — select the chip first, then open USB communication |
| Board doesn't appear as a keyboard after flashing | Reflash wasn't successful, or sketch wasn't uploaded before flashing — restore serial mode, re-upload, reflash |
| Typing is garbled or keys repeat | Baud rate must be exactly `9600`; make sure a release report (`releaseAll()`) always follows a press |

## Key code reference

| Key | HID code |
|---|---|
| a–z | `0x04`–`0x1D` |
| 1–9 | `0x1E`–`0x26` |
| 0 | `0x27` |
| Enter | `0x28` |
| Space | `0x2C` |

| Modifier | Bit |
|---|---|
| Ctrl | `0x01` |
| Shift | `0x02` |
| Alt | `0x04` |
| Win/Cmd | `0x08` |

## Customizing

### Changing the URL

Find this line near the bottom of `setup()`:

```cpp
typeString("start https://www.youtube.com/watch?v=vo5dAbV0HsQ&list=RDvo5dAbV0HsQ&start_radio=1\n");
```

Replace the URL between `start ` and the trailing `\n` with whatever link you want opened. Keep the `start ` prefix (it tells `cmd` to launch the link in the default browser) and the `\n` at the end (it presses Enter so the command actually runs).

`typeString()` only knows how to type a specific set of characters — letters, digits, space, and `. - _ / : = & ?`. If your URL uses a character that isn't in that list (like `%`, `+`, or `#`), add a new line to the `if/else if` chain inside `typeString()` with its HID code, following the same pattern as the existing ones.

### Changing the delays

There are two kinds of delay in the sketch, and they do different jobs:

- **`delay(100000)` at the start of `setup()`** — gives Windows time to recognize the Uno as a new USB keyboard before anything is typed and also allows the person time to login, so the code uploads after the computer has been unlocked. If you shorten this too much, the first keystroke gets sent before Windows is listening and is lost. Safe to increase if it's unreliable on your PC; risky to decrease much below ~3000.
- **`delay(300)` after opening Run, and `delay(600)` after typing `cmd`** — give each window time to actually open before the next command is typed into it. If text starts appearing partially in the wrong window (e.g. `cmd` gets typed into the Run box before it's gone, or the `start` command fires before Command Prompt has finished opening), increase the relevant delay. Slower PCs need longer waits here.
- **`delay(2)` twice inside `tapKey()`** — controls typing speed: how long each key is held, and the gap before the next one. `2` is close to the practical minimum; going lower risks dropped or jumbled characters. If typing comes out garbled, raise it to `5` or `10`.

### Running something other than a URL

The sketch doesn't have to open a link. Since it's typing into Command Prompt, you can replace the `typeString("start https://...")` line with any command, for example:

```cpp
typeString("echo Hello!\n");             // prints text
typeString("notepad\n");                 // opens Notepad
typeString("start chrome\n");            // opens Chrome with no specific page
```

## Credits

Keyboard/restore firmware based on Darran Hunt's Arduino HID firmware project.
