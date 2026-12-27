# Stack-chan

A palm-size robot that turns its head and looks at you.

![Stack-chan](picture.jpg)

**[Want one made? Vote for it on OHub](https://o-hub.ai/group-build-stackchan)**. Voting is free.

**Designed by Shinya Ishikawa and the Stack-chan community.** The original, with its firmware and latest files: **[stack-chan/stack-chan](https://github.com/stack-chan/stack-chan)**. If you like it, give them a star first.

## What is in here

| | |
| --- | --- |
| `assembly` | How to put it together |
| `board` | Gerbers, parts list and placement |
| `prints` | 3D-printed parts |
| `picture.jpg` | Our render of the design files |

## What we changed

- The Gerbers were exported with KiCad 10 from the project's `schematics/m5-pantilt` board file at `9b99e43a`, unchanged.
- In `bom.csv` we filled in the part numbers of J1, J3, J8, J6 and SW1, replaced the LCSC number of D1, and left out J2 and R9 to R12. R9 to R12 are for PWM servos; with serial servos they would join pins of the M5Stack.
- The board is 50 × 50 mm, 2 layers, 1.6 mm, lead-free HASL, parts on both sides. J1 must be the version without locating posts.

## License

[Apache-2.0](LICENSE), as the original.
