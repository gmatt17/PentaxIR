# TK16 Arduino bring-up

This document records the vendor-documented TK16 interface and the first hardware validation procedure.

## Vendor reference

Lonely-Binary TinkerBlock:
- [TK16 IR sender Arduino example](https://github.com/Lonely-Binary/TinkerBlock/blob/main/blocks/tk16-ir-sender/arduino/ir_sender/ir_sender.ino)
- [TK16 NEC sender wiring and example](https://github.com/Lonely-Binary/TinkerBlock/blob/main/blocks/tk15-ir-receiver/arduino/ir_send_nec/ir_send_nec.ino)

The second example is stored under the TK15 receiver block in the vendor repository, but its header explicitly identifies it as a TK16 sender example.

## Uno wiring

Count the connector positions from the square pad, with the component side facing up and the header at the bottom, as described by the vendor:

| TK16 pin | Arduino Uno |
|---|---|
| GND | GND |
| VCC | 5V |
| NC | Not connected |
| SIGNAL | D3 |

The vendor states that 5V provides full range and 3.3V also works with shorter range. Use 5V for this Uno bring-up test.

## Software

Install **IRremote by shirriff, z3t0 and ArminJo, version 4 or later**.

The vendor example calls:

```cpp
IrSender.begin(3);
IrSender.sendNEC(0x04, 0x16, 0);
```

The vendor documents the Uno's D3 signal pin and notes that the Uno generates the carrier in software. It calls `Serial.flush()` before transmission to avoid serial interrupt activity creating a gap in the tone.

## What this test proves

The accompanying `arduino/tk16_test/tk16_test.ino` is a generic NEC test pattern. It checks the Arduino-to-TK16 wiring and whether the module emits a modulated IR signal that can be received by a compatible IR receiver.

It does **not** implement Pentax IR, and the example NEC address/command are not Pentax codes.

## Engineering notes

- The TK16 is treated as the IR LED driver. The Arduino-IRremote library generates the carrier-modulated waveform.
- A separate 2N2222A driver is not included in this initial test because the vendor's documented TK16 wiring connects SIGNAL directly to the Arduino output.
- The vendor's example uses a 38 kHz NEC carrier. This does not independently establish the exact carrier frequency or waveform required by every Pentax command.
- Do not infer electrical ratings beyond the vendor's stated 5V/3.3V VCC guidance without additional module documentation or measurement.
