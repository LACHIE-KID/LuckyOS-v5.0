# Lucky OS v5.0 🚀

A lightweight, bare-metal 32-bit x86 operating system written from scratch in C, Assembly, and Objective-C!

## 🌟 Key Features
* **Multi-Language Kernel**: Combines C99, x86 Assembly (NASM), and GNU Objective-C runtime in Protected Mode.
* **VGA Text Engine**: Custom 80x25 VGA display handling with full color palette support.
* **Keyboard Driver**: Custom PS/2 controller driver with shift key scancode support for uppercase/symbols.
* **PC Speaker Audio**: Built-in frequency generator for 8-bit boot chimes and beeps.
* **Interactive Shell**: Packed with custom commands, utilities, and visualizers.

---

## 🛠️ Included Shell Commands

| Command | Description |
| :--- | :--- |
| `help` | Lists all available system commands |
| `matrix` | Runs a green VGA digital rain animation |
| `calc` | Pre-calculated math testing engine |
| `beep` | Plays an 8-bit boot chime over the PC speaker |
| `sysinfo` | Displays architecture and VGA hardware details |
| `palette` | Displays all 16 VGA background and text colors |
| `repeat <text>` | Echoes custom input text to the terminal screen |
| `roll` | Simulates a 6-sided dice roll (D6) |
| `flip` | Performs a random coin flip (HEADS / TAILS) |
| `ASCII` | Prints an ASCII art banner |
| `memory` | Prints RAM layout and kernel loading offsets |
| `name p` | Outputs user identity and privileges |
| `lock` | Locks terminal screen until ENTER is pressed |
| `cyber` | Engages cyberpunk visualizer theme |
| `disco` | Flashes dynamic VGA background colors |
| `align` | Displays screen calibration bounds |
| `panic` | Simulates a CPU halt / Kernel Panic state |
| `reboot` | Resets the x86 CPU via the 8042 keyboard controller |
| `time` | Executes the external Objective-C time module |
| `clear` | Clears the terminal screen |

---

## ⚙️ Building & Running

### Prerequisites
Ensure you have the following tools installed on your Linux environment:
* **NASM** (Netwide Assembler)
* **GCC** (32-bit multilib support enabled: `gcc-multilib`)
* **GNU Linker (`ld`)**
* **QEMU** (`qemu-system-i386`)

### Build Script (`m.sh`)
Execute the built-in build script to compile the kernel, link object files, and launch QEMU automatically:

```bash
chmod +x m.sh
./m.sh