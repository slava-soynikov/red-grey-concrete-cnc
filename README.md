# Red-Grey Machines – Concrete CNC Router

A gantry CNC router whose machine bed is cast from **UHPC (ultra-high-performance concrete)** instead of being welded from steel or bolted from aluminium profiles. Concrete gives high mass and vibration damping at low cost; lightweight foam cores form a ribbed, waffle-like structure that keeps the weight manageable.

Mechanics are designed in SolidWorks; the control electronics (signal conditioning, power distribution, driver monitoring, spindle sync, tool-length sensor) are custom PCBs designed in DipTrace.

> **Status:** in production use – running about 14 hours a day in two shifts.

Built under **Red-Grey Machines**, the name under which I design and build custom machines.

![The finished machine: UHPC bed, gantry with HGR20 rails and ball screw, spindle with dust shoe](docs/images/machine-front.jpeg)

## Key specifications

| | |
|---|---|
| Machine bed | UHPC (Microdur), basalt-sand filler, foam cores, cast in a melamine-board formwork |
| Linear axes | 1200 mm and 600 mm linear modules, HGR20/HGW20 profile rails, SFU1605 ball screws (Z: SFU1204) |
| Gantry | dual-motor axis (Y1/Y2), concrete traverse variant |
| Drives | NEMA 23 closed-loop steppers – 4 Nm (X/Y), 1.2 Nm (Z); CL57T closed-loop drivers; 48 V / 350 W supplies |
| Spindle | 1.5 kW, ER11, Ø65 mm, VFD-driven |
| Controller | Estlcam controller board + custom coupling/signal boards |
| Sensors | inductive limit switches, custom tool-length sensor |
| Working area | 800 × 1000 × 170 mm |
| Material cost | ≈ 2 500 € (see [BOM](docs/BOM.md)) |

![Complete machine on its stand with drawers, control panel and swing-out laptop tray](docs/images/machine-overview.jpeg)

## Building the concrete bed

The bed is cast in place on top of the stand. A melamine-board formwork defines the outer shape; foam blocks pinned to the base displace concrete and leave a ribbed, waffle-like structure that keeps the bed stiff but much lighter than a solid slab.

| | |
|---|---|
| ![Formwork base with positioning pins](docs/images/bed-casting-01.jpg) | ![Foam cores placed in the formwork](docs/images/bed-casting-02.jpg) |
| 1 · Formwork base with positioning pins | 2 · Foam cores placed and pinned |
| ![Foam cores, close-up](docs/images/bed-casting-03.jpg) | ![Formwork ready for casting](docs/images/bed-casting-04.jpg) |
| 3 · Cores and anchors, close-up | 4 · Formwork ready for casting |
| ![After curing: concrete ribs between the foam cores](docs/images/bed-casting-05.jpg) | |
| 5 · After curing: concrete ribs between the foam cores | |

## Repository layout

```
hardware/                       SolidWorks sources, STEP/DXF exports, Estlcam CAM files (*.e10/*.e12)
  ass-macine-komplet-beton-traverse-with-stand.SLDASM   ← top-level assembly (current)
  X/variant-beton/              X axis, concrete-traverse variant (current)
  Y/                            Y axis (ass-y-achse.SLDASM is current)
  Z-New-2/                      Z axis (ass-z-backwards.SLDASM is current); Z/, Z-New/ are earlier versions
  Stanina/                      machine bed, formwork drawings (DXF/)
  Stand/                        base frame and electronics cabinet
  PowerChain/                   printable/cuttable cable-chain links
  CompTisch/                    computer table
  Electronic/                   PCBs (DipTrace *.dch schematics, *.dip layouts), gerber/, STEP models, BOM/
cam/                            Estlcam tool table and settings
firmware/driver-monitor/        ATtiny212 sketch: watches power and alarm lines of all stepper drivers
docs/                           BOM, photos (docs/images/)
```

The SolidWorks folder structure is kept as designed so that assembly references resolve. Several folders still contain earlier design iterations next to the current ones; the current files are marked above.

## Electronics

| Board | Files (latest) | Purpose |
|---|---|---|
| Signal / coupling board | `signal-board`, BOM in `Electronic/BOM/` | optocoupled pulse, alarm and control I/O between controller, drivers and VFD; ATtiny212 driver monitor |
| Motor power board | `power-motor-board-v7.dip` | power distribution to the stepper drivers |
| Motor/encoder power | `motor-encoder-power-v3.dch` | motor and encoder supply wiring |
| Spindle sync inputs | `spindel-sync-inputs-v4.dip` (+ single-sided variant), schematic `spindel-sync-inputs-zwischenstand.dch` | spindle/VFD synchronisation inputs |
| Impulse switch | `stromstossschalter-v2.dip` | latching power switch |
| TTL–RS232 adapter | `ttl-rs232-v2.dip`, case in `Electronic/STL/` | serial interface |
| Tool-length sensor | `gerber/InstrMesser/InstMesser-v2.dip` | tool length measurement |
| Lighting | `light.dip`, `lightjoiner.dip` | work-area LED lighting |

Only the current revision of each board is published. Test boards (`*-test-board`, `test-alm-board`) are measurement aids used during bring-up.

### Driver monitor firmware

`firmware/driver-monitor/driver-monitor.ino` runs on an ATtiny212 (megaTinyCore). It reads the power-good and alarm outputs of the X, Y1, Y2 and Z drivers; if any driver loses power or raises an alarm, it sets the corresponding output to the controller and blinks the status LED.

## Opening the files

* **SolidWorks** for `*.SLDPRT/*.SLDASM/*.SLDDRW`; everyone else can use the STEP and DXF exports.
* **DipTrace** for `*.dch` (schematic) and `*.dip` (PCB); Gerber files for manufacturing are in `Electronic/gerber/`.
* **Estlcam** for `*.e10/*.e12` CAM projects.

Large binary files are stored with [Git LFS](https://git-lfs.com/).

## Third-party models

Purchased components (stepper drivers, power supply, terminal blocks, connectors) are either modelled by me or taken from the [GrabCAD](https://grabcad.com/library) community library so that the assemblies are complete. Community models remain the work of their respective authors.

## License

Hardware design files are released under the **CERN Open Hardware Licence Version 2 – Strongly Reciprocal** ([CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt)); see [LICENSE](LICENSE).
