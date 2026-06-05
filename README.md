<div align="center">

# Raspberry Pi Zero 2 W Bare-Metal Bootloader
### Phase 1 -  LED Hardware Validation

<p>
  <img src="https://img.shields.io/badge/Board-Raspberry%20Pi%20Zero%202%20W-C51A4A?style=for-the-badge&logo=raspberrypi&logoColor=white" alt="Board Badge" />
  <img src="https://img.shields.io/badge/Architecture-ARMv8--A%20AArch64-0A66C2?style=for-the-badge" alt="Architecture Badge" />
  <img src="https://img.shields.io/badge/Execution-Bare%20Metal-1F883D?style=for-the-badge" alt="Execution Badge" />
  <img src="https://img.shields.io/badge/Language-Assembly%20%2B%20C-F39C12?style=for-the-badge" alt="Language Badge" />
</p>

<p>
  <img src="https://img.shields.io/badge/Status-Phase%201%20Complete-2EA043?style=flat-square" alt="Status Badge" />
  <img src="https://img.shields.io/badge/Focus-Bootloader%20%7C%20MMIO%20%7C%20GPIO-6F42C1?style=flat-square" alt="Focus Badge" />
  <img src="https://img.shields.io/badge/Target-Broadcom%20BCM2710A1-8B5CF6?style=flat-square" alt="Target Badge" />
</p>

A premium bare-metal systems project built from scratch in **ARMv8 64-bit Assembly** and **C** for the **Raspberry Pi Zero 2 W**, executing directly on the **Broadcom BCM2710A1 SoC** without Linux, kernel services, or driver abstractions.

</div>

***

## Overview

This project validates a complete early-boot and hardware-control pipeline by blinking the onboard **ACT LED** entirely from bare-metal code.

It is designed to demonstrate practical low-level engineering ability in:
- Boot flow understanding
- AArch64 startup programming
- Linker-controlled memory mapping
- Multicore core parking
- MMIO-based GPIO control
- Hardware-first debugging without OS support

***

## Validation Goals

This phase proves that the platform bring-up path is correct from build output to real hardware execution.

| Validation Area | What it proves |
|---|---|
| Cross-compilation | The toolchain generates a valid AArch64 bare-metal binary |
| Linker placement | The boot image is mapped correctly to `0x80000` |
| Startup code | Stack setup and `.bss` initialization are working |
| Multicore handling | Only Core 0 continues while other cores are safely parked |
| MMIO register control | GPIO is configured and driven directly through hardware registers |
| Physical confirmation | The ACT LED blink confirms successful execution on the board |

***

## Architecture

### Raspberry Pi boot chain

The Raspberry Pi Zero 2 W uses a **GPU-first boot process**, so control reaches the ARM CPU only after the VideoCore firmware completes early initialization.

```text
[ VideoCore ROM ]
        ↓
[ bootcode.bin ]
        ↓
[ start.elf ]
        ↓
[ config.txt -> arm_64bit=1 ]
        ↓
[ kernel8.img loaded at 0x80000 ]
        ↓
[ ARM Core 0 starts execution ]
```

### Execution model

```text
Power On
   ↓
GPU boot stages complete
   ↓
ARM Core 0 enters boot.S
   ↓
Secondary cores parked with WFE
   ↓
Stack pointer initialized
   ↓
.bss cleared manually
   ↓
main() executes
   ↓
GPIO29 configured as output
   ↓
ACT LED blinks forever
```

***

## Repository Structure

```text
.
├── src/
│   ├── boot.S      # Assembly startup: core filtering, stack init, .bss clearing
│   └── main.c      # GPIO MMIO setup and LED blink loop
├── linker.ld       # Linker script placing the binary at 0x80000
├── .gitignore      # Ignore build artifacts and temporary outputs
└── README.md
```

***

## Core Components

### `src/boot.S`

This file handles the earliest CPU state after the firmware hands over execution.

**Responsibilities**
- Read `mpidr_el1` to determine the executing core.
- Allow only **Core 0** to continue.
- Park **Cores 1-3** in a `wfe` loop.
- Initialize the stack pointer manually.
- Zero the `.bss` section before entering C.

### `src/main.c`

This file performs the LED blink logic using direct register programming.

**Key concepts**
- Peripheral base address: `0x3F000000`
- `volatile` register access for hardware-safe writes
- Function select configuration for **GPIO 29**
- Direct output control using `GPSET0` and `GPCLR0`
- Delay loop for visible timing

### `linker.ld`

This file guarantees that the final bootable image matches the Raspberry Pi firmware's expected load address.

```ld
ENTRY(_start)
```

The boot entry must align with the GPU-loaded binary image at `0x80000`, otherwise execution will fail immediately.

***

## Hardware Control

This project uses **memory-mapped I/O (MMIO)** to communicate with peripherals directly.

```c
#define MMIO_BASE 0x3F000000
```

Instead of using a driver model, the firmware writes directly to the GPIO control registers, which changes the voltage level on the ACT LED pin.

***

## Demo Output

### Expected result
- Board powers on successfully.
- GPU firmware hands off execution.
- The onboard **green ACT LED** begins a clean continuous blink pattern.

### Recommended demo assets
- Terminal build output from Linux
- SD card boot partition contents
- Power-on recording of the Raspberry Pi Zero 2 W
- Close-up video of the ACT LED blinking
- Optional overlay text: `Boot OK • MMIO OK • Bare-Metal Execution Confirmed`

> A simple LED blink in bare metal is not just a visual demo — it is proof that the entire early boot chain, memory layout, and hardware register control path is working.

***

## Files to Commit

These files belong in the GitHub repository:

```text
src/boot.S
src/main.c
linker.ld
.gitignore
README.md
```

***

## SD Card Files

These files are required on the microSD boot partition for hardware boot, but are usually not tracked in Git:

```text
bootcode.bin
start.elf
config.txt
kernel8.img
```

### `config.txt`

```ini
arm_64bit=1
```

***

## Build Pipeline

```text
boot.S    -> assemble
main.c    -> compile
objects   -> link with linker.ld
ELF       -> objcopy to kernel8.img
kernel8.img + firmware files -> SD card
SD card   -> Raspberry Pi Zero 2 W
Power on  -> ACT LED blinking
```

***

## Engineering Value

This repository is a strong portfolio project for roles involving:
- Embedded systems
- Firmware development
- Board support package work
- Silicon bring-up
- Platform initialization
- Low-level ARM software engineering

It highlights the ability to work in an environment where debugging depends on **understanding the architecture**, not on high-level tooling.

***

## Next Phase

The next milestone is to bring up the **Mini UART** and stream serial debug output to a host machine, enabling real runtime visibility beyond LED-only validation.

Planned progression:
- UART initialization
- Transmit routine implementation
- Basic debug logging
- Fault isolation through serial output

***

## Showcase Ideas

For GitHub, LinkedIn, or resume projects, this repository is best presented with:
- A short hardware demo video
- One architecture diagram or boot flow diagram
- A screenshot of the Linux build terminal
- A brief explanation of why `0x80000` matters
- A note on why secondary cores must be parked

***

## Tags

`bare-metal` `raspberry-pi` `aarch64` `armv8` `embedded-systems` `firmware` `mmio` `bootloader` `gpio` `low-level-programming`

***

<div align="center">

### Built for low-level systems engineering practice and hardware-first validation.

</div>