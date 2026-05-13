# Isolated-Word Speech Recognition on ATmega32A

A real-time, on-device speech recognizer for **8 spoken words**, running entirely on an ATmega32A with **2 KB of RAM and no external memory**. Audio comes in through a MAX9814 electret pre-amp, is sampled at 8 kHz by the on-chip ADC, and is reduced frame-by-frame into a tiny feature vector that is matched against templates stored in Flash. The recognised word lights one of eight LEDs and is shown on the on-board 16×2 LCD.

Words by default: `ON · OFF · START · STOP · LEFT · RIGHT · UP · DOWN`.

---

## 1. Why no external SRAM?

You bought a **UT62256CPC** (32 KB parallel SRAM). Unfortunately:

- The ATmega32A has **no XMEM (external memory) interface** — that bus exists only on the 64-pin AVRs (ATmega64/128/1280, etc.).
- Bit-banging UT62256CPC needs **15 address + 8 data + 3 control = 26 GPIO**.
- On your board PORTC (8) is taken by the LCD, PB5–PB7 (3) by the ISP header, PD0/PD1 (2) by USB-TTL, plus the pot/DIP/buttons. There simply aren't 26 free pins.

So we don't use the SRAM. Instead the firmware **never stores raw audio**: every 16 ms frame is reduced on-the-fly to two bytes (energy + zero-crossing-rate). A whole utterance fits in ~96 bytes of RAM.

If later you migrate to an **ATmega128A** on a separate board, the same firmware can be extended to use UT62256CPC on the XMEM bus.

---

## 2. Hardware additions

You only need to add three things to the existing board:

| Item | Quantity |
|---|---|
| MAX9814 module | 1 |
| 5 mm LED + 330 Ω resistor | 6 (the board already has 2 LEDs on PB0/PB1 we'll reuse) |
| Jumper wires | a handful |

Optionally one push-button if you don't want to use the on-board SW2 as the manual trigger.

### 2.1 MAX9814 wiring

| MAX9814 pin | Connect to |
|---|---|
| `VDD` | board **+5 V** rail |
| `GND` | board **GND** |
| `OUT` | **PA1** (pin 39 of the ATmega32A) — this is ADC1 |
| `GAIN` | **leave floating** (≈ 60 dB gain). Tie to VDD for 40 dB or GND for 50 dB if it clips. |
| `A/R`  | leave floating (default attack/release ratio) |
| `SHDN` | leave floating or tie to VDD |

Keep the wires short; if you can, route the MAX9814 GND directly to the MCU GND pin rather than through a long breadboard rail.

### 2.2 LEDs (one per word)

| Word index | Word | MCU pin | Notes |
|---|---|---|---|
| 0 | ON    | **PB0** | reuses the on-board GREEN LED |
| 1 | OFF   | **PB1** | reuses the on-board RED LED |
| 2 | START | PB2 | external LED + 330 Ω to GND |
| 3 | STOP  | PB3 | external LED + 330 Ω to GND |
| 4 | LEFT  | PA2 | external LED + 330 Ω to GND |
| 5 | RIGHT | PA3 | external LED + 330 Ω to GND |
| 6 | UP    | PA4 | external LED + 330 Ω to GND |
| 7 | DOWN  | PA5 | external LED + 330 Ω to GND |

Each external LED: anode → MCU pin, cathode → 330 Ω → GND.

### 2.3 Jumpers on the existing board

| Jumper | Set to | Why |
|---|---|---|
| **JP1** (LCD `E`) | route to **PD4** | so `lcd.c` can pulse Enable |
| **JP2** (LCD `RS`) | route to **PD3** | so `lcd.c` can set RS |
| LCD `R/W` | tie to **GND** | write-only mode (no busy-flag reads) |
| **JP3** (PA pot/extra path) | **OPEN** | leaves PA1 free for the mic |
| **JP4** | OPEN | not used |
| **JP5** (SW1 → PD7) | **CLOSED** | so SW1 can select DUMP mode at boot |
| **SW4** (DIP on PA6/PA7) | both OFF | not used; keeps PA6/PA7 idle |

> If your board's JP1/JP2 cannot reach PD3/PD4, route them to whatever GPIO they can reach and edit the macros `LCD_RS_BIT` / `LCD_EN_BIT` in `firmware/config.h`.

### 2.4 Full pin map

```
ATmega32A pin usage
-------------------
PA0 (40)  on-board potentiometer        (unused by firmware, leave alone)
PA1 (39)  MIC input (MAX9814 OUT)       <-- ADC1
PA2 (38)  LED: LEFT
PA3 (37)  LED: RIGHT
PA4 (36)  LED: UP
PA5 (35)  LED: DOWN
PA6 (34)  on-board DIP SW4-1            (set OFF, unused)
PA7 (33)  on-board DIP SW4-2            (set OFF, unused)

PB0  (1)  LED: ON         (on-board GREEN LED)
PB1  (2)  LED: OFF        (on-board RED LED)
PB2  (3)  LED: START
PB3  (4)  LED: STOP
PB4  (5)  /SS (free)
PB5  (6)  MOSI            (ISP header)
PB6  (7)  MISO            (ISP header)
PB7  (8)  SCK             (ISP header)

PC0..PC7  LCD D0..D7 (8-bit data, already wired on the board)

PD0 (14)  UART RX  (USB-TTL)
PD1 (15)  UART TX  (USB-TTL)
PD2 (16)  SW2  - manual trigger button (active LOW, pull-up enabled)
PD3 (17)  LCD RS (via JP2)
PD4 (18)  LCD EN (via JP1)
PD5 (19)  free
PD6 (20)  free
PD7 (21)  SW1  - mode select at boot (held = DUMP mode)
```

---

## 3. Software setup

### 3.1 Toolchain (Linux/macOS/WSL)

```bash
# Debian/Ubuntu/WSL
sudo apt install gcc-avr avr-libc avrdude make
# macOS (Homebrew)
brew tap osx-cross/avr && brew install avr-gcc avrdude make
```

On Windows, install **WinAVR** or use **Microchip Studio** + the `firmware/` folder as a project.

Verify:
```bash
avr-gcc --version
avrdude -?
```

### 3.2 Build

```bash
cd firmware
make
```

Expected output (sizes will be close to these):
```
AVR Memory Usage
----------------
Device: atmega32
Program:    ~4500 bytes  (~14 % of 32 KB Flash)
Data:        ~250 bytes  (~12 % of  2 KB RAM)
```

If `make size` shows Data > 1500 bytes you have a problem — check `MAX_FRAMES` in `config.h`.

### 3.3 Fuse settings (one time)

The board has an 11.0592 MHz crystal. Make sure the fuses match:

```bash
make fuses          # writes lfuse=0xFF, hfuse=0xC9
```

These select an external full-swing crystal, disable JTAG, keep SPI programming enabled, preserve EEPROM.

### 3.4 Flash

Edit `PROGRAMMER` in the Makefile if you don't use a USBasp (use `usbtiny`, `avrispmkII`, etc.). Then:

```bash
make flash
```

The ISP header `J1` on your board is the standard AVR-ISP-10 layout — plug your programmer in directly.

---

## 4. Recording the dataset and generating templates

The shipped `firmware/templates.h` has placeholder values that are good enough for the firmware to compile and demonstrate the LED/LCD output, but **recognition will be poor** until you train against your own voice.

### 4.1 Enter DUMP mode

1. Hold **SW1** (the one wired through JP5 to PD7) pressed.
2. Press the reset button **SW3** to reboot.
3. Release SW1 once the LCD shows `DUMP MODE`.

In DUMP mode the firmware still does VAD-triggered capture, but instead of classifying it dumps each utterance to UART as CSV:

```
---
0,12,3
1,38,7
2,141,21
...
END
```

### 4.2 Run the trainer

```bash
cd training
pip install -r requirements.txt
python record_and_train.py --port /dev/ttyUSB0 --reps 20
```

(Use `COM5` or whatever your USB-TTL appears as on Windows.)

For each of the 8 words the script will prompt you 20 times. After each prompt, press Enter and then say the word once, clearly, into the mic from ~15 cm away. The script:

- reads the dumped frames over UART,
- runs **the same summary algorithm as `features.c`** (kept byte-identical so training matches inference),
- averages the 20 vectors per word,
- writes a fresh `firmware/templates.h`.

### 4.3 Re-flash with your trained templates

```bash
cd ../firmware
make flash
```

Now reboot **without** holding SW1 — the LCD shows `READY`. Speak a word and the matching LED + LCD line should respond.

### 4.4 Tuning

Open a serial monitor at 9600 baud (e.g. `picocom -b 9600 /dev/ttyUSB0`). Each utterance prints a line like:

```
frames=18 word=START dist=412 fv=70,160,30,14,30,7,80,160
```

- If words are **never triggered**: lower `VAD_THRESHOLD` in `config.h` (try 15 or 10), rebuild. Watch how high the energy goes during silence by looking at the `e_mean` field in the dumped frames.
- If background noise triggers captures: raise `VAD_THRESHOLD`.
- If the wrong word lights up: check the printed `dist`. Confusable pairs (ON/OFF, UP/DOWN) might need shorter words or more training reps.
- If `dist` for the correct word is consistently above some value, set that value as the second arg of `classify(...)` in `main.c` to enable a "?" reject class for noise.

---

## 5. How it works (one-paragraph version)

Timer1 fires at exactly 8 kHz (`OCR1A = 1381` from the 11.0592 MHz / 1 prescaler). Each tick starts an ADC conversion on PA1; the ADC complete-interrupt grabs the 8-bit sample and writes it into a **double-buffered ring** of 128-sample frames. The main loop pulls a finished frame, computes energy (`Σ|x − dc| / N`) and zero-crossing rate, and stores **two bytes** per frame. When the energy drops below threshold for `VAD_HANGOVER` consecutive frames the utterance is closed. The frame stream is reduced to an 8-element summary vector (mean/peak/dispersion of energy and ZCR, peak position, duration). The classifier walks all 8 templates in PROGMEM, computes squared Euclidean distance with an early-exit, and returns the index of the minimum. That index drives the LED port and the LCD line.

---

## 6. Files

```
speech_recognition_atmega32/
├── README.md                       you are here
├── firmware/
│   ├── Makefile                    avr-gcc + avrdude build
│   ├── config.h                    pins, sample rate, thresholds
│   ├── adc.h / adc.c               Timer1-driven 8 kHz ADC capture
│   ├── features.h / features.c     per-frame + summary feature math
│   ├── classifier.h / classifier.c PROGMEM template matching
│   ├── templates.h                 word templates (regenerated by training)
│   ├── lcd.h / lcd.c               HD44780 1602A driver, write-only
│   ├── uart.h / uart.c             9600 8N1 polled UART
│   └── main.c                      top-level loop + DUMP/RECOGNISE modes
└── training/
    ├── requirements.txt
    └── record_and_train.py         dataset capture + templates.h generator
```

---

## 7. Mapping to the project deliverables

| Course requirement | Where it lives |
|---|---|
| Audio acquisition via ADC | `adc.c` (Timer1 + ADC ISR) |
| DSP on embedded hardware | `features.c` (DC removal, energy, ZCR) |
| Feature extraction | `features.c::features_per_frame` and `features_summarise` |
| Lightweight classification | `classifier.c` (Euclidean distance vs PROGMEM templates) |
| Memory/CPU optimisation | no floats, double-buffered frames, online feature reduction, no raw-audio buffer |
| Offline training pipeline | `training/record_and_train.py` |
| Real-time output | `main.c::led_set` + LCD print |
| LCD display of detected word (bonus) | `main.c` after `classify` |
| UART command/debug interface (bonus) | `uart.c`, prints per-utterance results |
| Trigger button | `BTN_BIT` (PD2 / SW2) |

---

## 8. Known limitations & easy improvements

- **Single template per word.** For better robustness, store K templates per word and take min distance. Costs `K × FV_LEN` more bytes of Flash, no extra RAM.
- **No MFCC.** Feasible (radix-2 FFT of 128 points takes ~6 ms on the AVR), but you'd need to add a Hann window and DCT. Start with energy+ZCR and only escalate if accuracy demands it.
- **Speaker dependence.** Re-train per speaker; or pool training across speakers for a noisier but speaker-independent template.
- **Reject class.** Set the second arg of `classify(fv, REJECT_THRESHOLD, &dist)` in `main.c` to a value just above the highest correct-match distance you observe in testing.
