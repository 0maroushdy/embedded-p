# Windows Setup — MPLAB X IDE + progisp

How to build the firmware in MPLAB X and flash it to the ATmega32A using progisp + a USBasp programmer.

---

## 1. Downloads (do these once)

| Tool | Where | Why |
|---|---|---|
| **MPLAB X IDE** (v6.x or newer) | `microchip.com/mplab/mplab-x-ide` | The IDE |
| **AVR 8-bit GNU Toolchain** (Windows) | `microchip.com/en-us/tools-resources/develop/microchip-studio/gcc-compilers` → "AVR 8-bit Toolchain (Windows)" | The actual avr-gcc compiler. MPLAB X does **not** ship this for AVR — you must install it separately. |
| **progisp 1.72** | search "progisp 1.72 download" — it's a small Chinese tool, distributed as a zip | The flasher GUI |
| **Zadig** | `zadig.akeo.ie` | One-time USBasp driver install |

Install MPLAB X with default options. For the AVR toolchain, unzip it somewhere stable, e.g. `C:\avr8-gnu-toolchain\` — remember this path, you'll point MPLAB X at it.

---

## 2. Register the AVR toolchain in MPLAB X

1. Launch MPLAB X.
2. **Tools → Options → Embedded → Build Tools**.
3. Click **Add…**
4. Base directory: `C:\avr8-gnu-toolchain\bin` (the folder containing `avr-gcc.exe`).
5. MPLAB X auto-fills the executable names. Set **Toolchain name** to `AVR-GCC` and click **OK**.
6. Confirm `AVR-GCC` now appears under **AVR (C)** in the toolchain list.

---

## 3. Create the MPLAB X project

1. **File → New Project → Standalone Project → Next**.
2. Family: **AVR 8-bit**, Device: **ATmega32A** → Next.
3. Tool: **No Tool** (we'll flash with progisp, not MPLAB) → Next.
4. Compiler: **AVR-GCC** (the one you just registered) → Next.
5. Project name: `speechrec`. Project location: anywhere convenient.
   **Important:** put the project folder **outside** the `firmware/` folder so MPLAB doesn't mix its own files with ours. E.g. `C:\Users\you\Documents\speechrec_mplab\`.
6. Click **Finish**.

---

## 4. Add the source files

In the **Projects** pane on the left:

1. Right-click **Header Files → Add Existing Item…** Add all `.h` files from `firmware/`:
   `config.h`, `adc.h`, `features.h`, `classifier.h`, `templates.h`, `lcd.h`, `uart.h`.
2. Right-click **Source Files → Add Existing Item…** Add all `.c` files:
   `main.c`, `adc.c`, `features.c`, `classifier.c`, `lcd.c`, `uart.c`.

When the dialog asks, choose **"Copy to project folder"** (so the project is self-contained and MPLAB can find them on rebuild). After that, the MPLAB project no longer needs the original `firmware/` folder.

---

## 5. Project properties (the only step that matters for correctness)

Right-click the project → **Properties**.

### 5.1 AVR-GCC → Preprocessing and messages

Add `F_CPU=11059200UL` to **Preprocessor macros**.
Without this, every `_delay_ms` call and the UART baud calculation will be wrong.

### 5.2 AVR-GCC → Optimization

- Optimization level: **Optimize for size (-Os)**
- Other optimization flags: `-ffunction-sections -fdata-sections`

### 5.3 AVR-GCC → Linker → General

Add to **Other linker options**:
```
-Wl,--gc-sections
```
This drops unused code so the .hex stays small.

### 5.4 Save and build

Click **OK**, then press **F11** (or the hammer icon) to build.

You should see, near the bottom of the Output window:
```
Program Memory Usage : 2784 bytes  (8.5% Full)
Data Memory Usage    : 424 bytes   (20.7% Full)
BUILD SUCCESSFUL
```

The `.hex` file you need for progisp is now at:
```
<your-project-folder>\dist\default\production\speechrec.production.hex
```

Rename or copy it to something shorter like `speechrec.hex` to keep your life simple.

---

## 6. Wire up the USBasp and install its driver (one time)

Plug the USBasp into a USB port. Windows will not recognise it natively.

1. Run **Zadig** (as Administrator).
2. **Options → List All Devices**.
3. From the dropdown, pick **USBasp**.
4. To the right of the green arrow, choose **libusb-win32** (or **libusbK** if libusb-win32 is missing).
5. Click **Replace Driver** (or **Install Driver** if first time).
6. Wait for "Driver Installation: SUCCESS".

Disconnect and reconnect the USBasp. Open Device Manager — it should appear under **libusb-win32 devices** as `USBasp`.

---

## 7. Connect the programmer to the board

USBasp 10-pin ribbon → **J1 (AVR-ISP-10)** on your board. The connector is keyed.

Power the board (either from the USB-TTL adapter, an external 5 V supply, or — on most USBasp clones — by setting the USBasp's **JP3 / "supply target"** jumper so it powers the board over the cable). **Do not** power the board from two sources at once.

---

## 8. Flash with progisp

1. Launch `progisp.exe`. (If your antivirus complains, it's a false positive on the unsigned binary — extract from a fresh download and trust it.)
2. **PRG ISP** dropdown: select **USBasp**.
3. **Select Chip**: choose **ATmega32** (ATmega32A is the same silicon, same signature).
4. Click **Rd** (Read) under "Chip Signature". You should see a non-zero signature like `1E 95 02`. If it reads `00 00 00` or `FF FF FF`, the wiring or driver is wrong — go back to Section 6.
5. **File → Load Flash** → pick `speechrec.hex`. The lower window will show the parsed bytes.
6. In the **Program** panel, **uncheck** "Erase All" only if you want to preserve EEPROM; for a fresh flash, leave defaults (Erase + Write Flash + Verify).
7. Click **Auto**. Wait a few seconds. Status bar should show "Flash Successful".

---

## 9. Set fuses (do this once, the very first time)

The board uses an 11.0592 MHz external crystal. The factory fuse settings will be wrong for this. In progisp's **Fuse** panel:

| Fuse | Value | Meaning |
|---|---|---|
| **LFuse** | `0xFF` | external full-swing crystal, longest startup |
| **HFuse** | `0xC9` | JTAG disabled, SPI programming on, EEPROM preserved on chip erase |

Procedure:
1. Type `FF` into the LFuse field and `C9` into the HFuse field.
2. Click **Write** in the fuse panel.
3. Click **Read** to verify they read back as `FF` / `C9`.

> ⚠️ **Do not write `lfuse = 0x00` or anything that selects "external clock" instead of "external crystal".** That would brick the chip until you connect an external clock signal. `0xFF` for low fuse is the safe choice for your board.

After fuses are set once, you don't need to repeat this. Future updates are just **Load Flash → Auto**.

---

## 10. First boot smoke test

1. Disconnect USBasp.
2. Power the board.
3. The 16×2 LCD should display `READY` within a second.
4. Open a serial monitor on the USB-TTL port at **9600 8N1**. (PuTTY, Tera Term, or the terminal in MPLAB X all work.)
5. Speak a word into the MAX9814. You should see a line on the serial monitor like:

   ```
   frames=18 word=START dist=412 fv=70,160,30,14,30,7,80,160
   ```

   …and the LED for the matched word should light up for ~1.5 s.

If the LCD shows nothing: re-check the JP1/JP2 jumpers route LCD `E`/`RS` to PD4/PD3 (Section 2.3 of the main README), and that LCD `R/W` is grounded.

---

## 11. Recording your training set on Windows

Once the firmware boots, generate your own templates:

1. Hold **SW1** down, press the reset button **SW3**, release SW1 once the LCD shows `DUMP MODE`.
2. Open **PowerShell** in the project root and:
   ```powershell
   cd training
   pip install -r requirements.txt
   python record_and_train.py --port COM5 --reps 20
   ```
   Replace `COM5` with whatever your USB-TTL adapter shows up as in **Device Manager → Ports (COM & LPT)**.
3. Follow the prompts: 8 words × 20 reps each. The script overwrites `firmware/templates.h`.
4. **Copy the new `templates.h` into your MPLAB project's `Header Files` folder** (overwriting the old copy). MPLAB doesn't share files with the original `firmware/` directory once they've been copied in.
5. Rebuild (**F11**), reflash (Section 8). Reboot without holding SW1 — you're in RECOGNISE mode with your own voice.

---

## 12. Common Windows-specific issues

| Symptom | Fix |
|---|---|
| MPLAB X says "AVR-GCC not found" when building | Toolchain path was wrong in Section 2. Re-do **Tools → Options → Embedded → Build Tools**. |
| `_delay_ms` produces a warning about unknown `F_CPU` | The `F_CPU=11059200UL` macro wasn't added in Section 5.1. Add it and rebuild. |
| progisp shows `Chip Enable Program Error` | Wiring or driver issue. Re-run Zadig (Section 6); double-check the ISP cable orientation; make sure target is powered. |
| progisp signature reads `00 00 00` | Same — usually the target isn't powered, or USBasp's "supply target" jumper isn't set. |
| Serial monitor shows garbage characters | Wrong baud, or `F_CPU` macro missing in MPLAB. Set monitor to **9600 8N1** and verify Section 5.1. |
| LCD shows blocks (■■■■…) | LCD initialised but not receiving data — check JP1/JP2 routing and that LCD `R/W` is grounded. |
| Build is fine but the chip resets every few seconds | Brown-out fuse, or noisy 5 V rail. Add a 100 nF cap close to VCC/GND on the MCU. |
| "AVR device not responding" after fuse change | If you accidentally selected internal RC clock or external clock fuse, you need to feed an external clock pulse to XTAL1 to recover. The values in Section 9 are safe. |

---

## 13. Quick-reference build/flash loop

After the initial setup, the iteration cycle is just:

1. Edit code in MPLAB X.
2. **F11** to build.
3. progisp → **Load Flash** → `…\dist\default\production\speechrec.production.hex` → **Auto**.
4. Reset the board (press SW3) — the new firmware runs immediately.
