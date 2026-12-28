# Fabrication

Source file supplied by Megan Ammari as `Star v4.stl` from the AI Makers Drive folder and retained here as `mood-signal-enclosure.stl` without geometry modification. Repository copies use ASCII STL encoding; triangle coordinates and normals are preserved from the supplied binary export.

## Inspection

- Binary STL, 377,184 bytes, 7,542 triangles
- Overall bounds: 160.869 × 82.473 × 18.751 mm
- Four geometrically independent closed components
- Edge check: 11,313 unique edges, 0 boundary edges, 0 non-manifold edges
- SHA-256 combined file: `056ee76facd80d8250a52c34942088fe6202141ae28838e59e68aa64e403fb94`

## Separated components

Separation preserved original triangle geometry and coordinates.

| File | Triangles | Bounds mm |
|---|---:|---|
| `enclosure-shell-a.stl` | 3,402 | 71.745 × 68.692 × 16.000 |
| `enclosure-shell-b.stl` | 2,892 | 71.755 × 78.127 × 18.751 |
| `button-a.stl` | 646 | 9.385 × 9.400 × 9.100 |
| `button-b.stl` | 602 | 9.385 × 9.400 × 9.100 |

Print components in the orientation supplied, with the flat base on the build plate, and inspect overhangs in your slicer before printing. The archived slicer screenshot records an Anycubic Kobra S1, 0.4 mm nozzle, PLA, 0.28 mm layer-height preset, automatic tree supports with a 40 degree threshold and build-plate-only supports. This is historical evidence, not a universal profile; infill and temperatures were not verified. No printer-specific G-code is included.

Licence: CC BY-NC 4.0 for the original enclosure design and STL files. See `../LICENSE`.
