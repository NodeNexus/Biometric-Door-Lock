# Fingerprint door lock

A known finger opens the latch for three seconds. New fingers are added from the Serial Monitor.

**[Try it in your browser](https://nodenexus.github.io/Biometric-Door-Lock/)**

[![Fingerprint door lock, shown in its browser demo](https://nodenexus.github.io/Biometric-Door-Lock/preview.png)](https://nodenexus.github.io/Biometric-Door-Lock/)

## What it does

- Opens a servo latch for enrolled fingers and closes it again.
- Adds and erases fingers over the Serial Monitor, with no second sketch.
- Pauses for 30 seconds after five wrong fingers in a row.
- Treats a smudged print as "try again", not as a wrong finger.
- Rejects weak matches, with a limit you can raise.

## Parts

- Arduino Uno
- Optical fingerprint sensor (R307, AS608 or similar)
- Servo
- Green and red LED, each with a 220 Ω resistor

## Wiring

| Part | Pin | Board |
|---|---|---|
| Fingerprint sensor | TX | D2 |
| Fingerprint sensor | RX | D3 |
| Servo | signal | D9 |
| Green LED | + | D6 |
| Red LED | + | D7 |

Check the supply voltage printed on your sensor. Give the servo its own 5 V supply if the board resets when it moves.

## Build it

1. Open `DoorLock.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Open the Serial Monitor at 9600 baud, send `e` and follow the instructions to add your finger.

Libraries, from the Arduino Library Manager: Adafruit Fingerprint Sensor Library 2.1.4, Servo 1.3.0.

## Commands

| Send | What happens |
|---|---|
| `e` | Enrol a finger. It asks for the same finger twice. |
| `x` | Erase every enrolled finger |

## Settings

At the top of `DoorLock.ino`:

| Setting | Default | What it does |
|---|---|---|
| `UNLOCK_MS` | 3000 | How long the latch stays open. |
| `MAX_WRONG`, `LOCKOUT_MS` | 5, 30 s | Wrong fingers in a row before a pause. |
| `MIN_CONFIDENCE` | 60 | Raise it if a wrong finger is ever accepted. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- Anyone who can reach the USB port can add a finger. Keep the board on the inside of the door.
- Decide how you get in when the power is out.

## Licence

[MIT](LICENSE)
