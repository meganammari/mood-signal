# Assembly guide

This is a prototype guide based on archived firmware, photographs and fabrication files. Steps marked verify require checking against the exact components in hand.

1. Print the two enclosure shells and two button caps from `../fabrication/`.
2. Test-fit display, board, battery, switch and buttons before soldering.
3. Wire the display and buttons on a bench setup using `../hardware/electronics.md`.
4. Install Arduino dependencies and upload the firmware.
5. Confirm the neutral expression appears and both buttons move through expressions without repeats or missed presses.
6. Plan the perfboard layout, keeping the display connector, USB access, switch and battery leads accessible.
7. Transfer the tested circuit to perfboard in stages, checking continuity and shorts after each stage.
8. Integrate power only after verifying battery polarity, protection, switch placement and charging method for the exact hardware.
9. Fit electronics into the enclosure without pinching wires or pressing on the LiPo cell.
10. Close the enclosure, fit button caps and run final checks: startup, all 25 expressions, button direction, display orientation, charging/access clearances and secure closure.

![Enclosure parts](../media/enclosure-parts.jpg)
![Prototype internals](../media/prototype-internals.jpg)
