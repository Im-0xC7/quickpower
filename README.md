# Quick Power

A Tesla-Menu overlay for Nintendo Switch (Atmosphere CFW) that provides reboot and shutdown buttons.

## Features

- **Reboot** — Restarts the console
- **Shutdown** — Powers off the console
- Confirmation prompts before each action to prevent accidental presses
- Press `B` to cancel and return to the main screen

## Requirements

- [Atmosphere CFW](https://github.com/Atmosphere-NX/Atmosphere)
- [nx-ovlloader](https://github.com/WerWolv/nx-ovlloader)
- [Tesla-Menu](https://github.com/WerWolv/Tesla-Menu)

## Installation

1. Download the latest `0_quickpower.ovl` from the [Releases](https://github.com/Im-0xC7/quickpower/releases) page
2. Copy `0_quickpower.ovl` to `sd:/switch/.overlays/` on your Switch's SD card
3. Reboot your console (or reload Tesla-Menu)

> [!NOTE]
> The `0_` prefix ensures this overlay appears at the top of the Tesla-Menu list, making it quickly accessible when you need to reboot or shut down.

## Usage

1. Open Tesla-Menu (default: `L + D-Pad Down + Right Stick press`)
2. Select **Quick Power** from the overlay list
3. Choose **Reboot** or **Shutdown**
4. Confirm your choice on the confirmation screen

## Building from Source

Requires [devkitPro](https://devkitpro.org/) with the `switch-dev` package installed.

```bash
# Clone the repository with submodules
git clone --recurse-submodules https://github.com/Im-0xC7/quickpower.git
cd quickpower

# Build
make
```

The output `0_quickpower.ovl` will be produced in the project root.

## License

GPL-2.0 — see [LICENSE](LICENSE) for details.

## Credits

- This project was written by AI ([Claude Code](https://claude.ai/code))
- [WerWolv](https://github.com/WerWolv) for Tesla-Menu, nx-ovlloader, and libtesla
- [switchbrew](https://github.com/switchbrew) for libnx
