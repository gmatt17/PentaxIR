# PentaxIR

Arduino-based Pentax infrared camera control, initially targeting the Pentax Q7 and TK16 IR sender module.

## Project goals

- Implement Pentax IR commands using an established IR library where practical.
- Keep the Pentax protocol implementation independent of the transmitter hardware.
- Prototype and validate transmission on Arduino Uno with the Lonely-Binary TK16 sender.
- Preserve measured protocol evidence and distinguish measurements from assumptions.
- Keep the protocol layer portable so a future Raspberry Pi implementation remains possible.
- Structure any library work with eventual upstream contribution in mind.

## Current development status

- Working carrier-frequency assumption: 38 kHz. This is an engineering assumption supported by preliminary measurements, not yet verified for every command.
- TK16 sender interface and electrical requirements are to be confirmed from the vendor's examples and hardware documentation before finalizing wiring.
- Pentax Zoom command is used for focus; Exposure command is used for shutter release.
- Exact raw timing captures and protocol details remain to be documented and validated.

## Repository layout

- `src/` — hardware-independent Pentax protocol code.
- `arduino/` — Arduino sketches and TK15/TK16 hardware tests.
- `protocol/` — captured IR data, timing measurements, and command definitions.
- `docs/` — wiring, setup, and test documentation.
- `upstream/` — notes and changes intended for possible contribution to Arduino-IRremote.

## Hardware reference

The Lonely-Binary TinkerBlock repository is the reference for the TK15 receiver and TK16 sender modules:

https://github.com/Lonely-Binary/TinkerBlock

## Status and evidence

Do not treat inferred values as confirmed protocol facts. Record measurement conditions, raw observations, and confidence alongside derived values.