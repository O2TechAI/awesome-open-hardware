# Christmas tree

A Christmas tree made from a circuit board, with 14 color lights and one button. It stands on your desk and runs from USB-C.

![Christmas tree](picture.jpg)

**[Want one made? Vote for it on OHub](https://o-hub.ai/group-build/christmas-tree)**. Voting is free.

## What is in here

| | |
| --- | --- |
| `kicad` | Schematic and layout, KiCad 10 |
| `board` | Gerbers, drill file, netlist and placement |
| `bom.csv` | 30 parts, 9 part numbers, all on the front |
| `names` | The front print with five example names; only this layer changes from tree to tree |
| `firmware` | The program for the ATtiny402, source in C and a HEX file |
| `desk-tree.step` | The board with its parts in 3D |
| `picture.jpg` | A render of the design files, not a photo |

![Five names](names/names.jpg)

## Making the board

58 × 76 mm, 2 layers, FR-4 1.6 mm, 1 oz copper, ENIG, green mask and white print on both sides. Tracks and gaps are 0.20 mm or more, and all 38 holes are 0.30 mm vias covered with mask. The gold line along the edge is meant to be bare.

- The lights face different ways. Take their rotation from `board/placement.csv`.
- WS2812B-2020 lights are moisture level 5a: bake the reel at 70 to 75 °C for 24 hours, then solder within 24 hours, at 245 °C or less.

## Using it

Each press of the button shows the next light color and keeps it: warm, red and green, ice, party. A new board shows red, green, blue and white in turn until the button is pressed.

## Not solved yet

- **Nobody has built one yet.** The board passes KiCad's checks and the firmware runs in a simulator.
- The stand is not part of these files.

## License

Hardware: [CERN-OHL-P-2.0](../LICENSES/CERN-OHL-P-2.0.txt). Firmware: [MIT](../LICENSES/MIT.txt). Copyright 2026 O2 AI (OHub).
