# Christmas ring

A red circuit board with a gold star that lights up when you touch it, on a steel ring with a green flex board around the finger.

![Christmas ring](picture.jpg)

**[Want one made? Vote for it on OHub](https://o-hub.ai/group-build/christmas-ring)**. Voting is free.

## What is in here

| | |
| --- | --- |
| `boards/RB-1` | The red board, 12 × 12 mm, 2 layers, 1.0 mm: the gold star, one light and the battery clip |
| `boards/FB-R` | The green flex board, 59.6 × 13.0 mm: the touch chip and three lights. The gold firs are its wiring |
| `metal` | The ring body for US 7 to 12, STEP. 316L stainless steel; inside 17.32, 18.13, 18.95, 19.76, 20.57 and 21.38 mm |
| `ring-assembled.step` | The whole ring |
| `picture.jpg` | A render of the design files, not a photo |

Each board folder has the KiCad file, Gerbers, parts list, placement and a STEP model.

## How it works

One TTP223-BA6 touch chip switches the lights: touch the star and they turn on, touch again and they turn off. It runs from one CR927, with no firmware.

![The circuit](circuit.jpg)

![Cut in half](cut-in-half.jpg)

## Making the boards

| | RB-1 | FB-R |
| --- | --- | --- |
| Material | FR-4, 2 layers, 1.0 mm | Polyimide flex, 2 layers, about 0.2 mm |
| Finish | ENIG, not HASL: the bare gold is the drawing | ENIG |
| Smallest track / gap / hole | 0.12 / 0.10 / 0.20 mm | 0.12 / 0.10 / 0.20 mm |
| Note | 8 half holes, 0.6 mm, 1.27 mm apart. Keep factory marks off the front | The middle tab folds up 90° once, along the line on User.Drawings |

## Other parts

One CR927 cell, two M1.2 × 3 mm stainless screws, one polyimide disc 9.5 mm across and 0.05 mm thick.

## Putting it together

1. Assemble the boards flat. On the red board solder D1 first, then the battery clip from the back, and cut its pins flush at the front.
2. Put a clear UV dome on D1, 2.0 mm across and about 0.75 mm high. Keep it off the gold star: the star is the touch key.
3. Feed the ends of the flex board out through the two openings in the head, then stick it into the channel with 0.05 mm double-sided tape.
4. Turn the red board a quarter turn anticlockwise, fold the tab of the flex board up and solder its four pads to the half holes. From the front, left to right: VBAT, GND, STARK, TOUCH.
5. Lay an insulating disc under the cell, put the cell in with its minus side to the red board, and close it with two M1.2 screws.

## Not solved yet

- **Nobody has built one yet.** The boards pass KiCad's design rule check. The current, the light and the touch still have to be measured on a first piece.
- **LED resistors.** All are 2.2 kΩ for now. A CR927 is a very small cell (about 23 mAh) and the lights draw a few mA, more than its data sheet is measured at. Try 1 k, 2.2 k and 4.7 k.
- **False touches.** The key sits in a steel head on a hand. C2 (0 to 50 pF, empty) is there to tune it.
- **Battery safety.** A coin cell is dangerous for a child who swallows it. The case must need a tool to open, and the screws must stay in when loosened. That part is not solved.

## License

Hardware: [CERN-OHL-P-2.0](../LICENSES/CERN-OHL-P-2.0.txt). Use it, change it, sell it; keep the notice. Copyright 2026 O2 AI (OHub).
