# gpiolinesunxi - 200micron component

Command line GPIO number translation tool for 200micron Buildroot

```
Usage: gpiolinesunxi <PIN_NAME>

Ex.
    gpiolinesunxi PA6    # Output: 6
    gpiolinesunxi A6     # Output: 6
    gpiolinesunxi PE4    # Output: 132
    gpiolinesunxi E4     # Output: 132
    gpiolinesunxi PF1    # Output: 161
    gpiolinesunxi F1     # Output: 161

Formula: 32 × pin_group_serial_number + pin_sub_number = gpio_line_number

Pin groups:
    PA/A = 0, PB/B = 1, PC/C = 2, PD/D = 3, PE/E = 4, PF/F = 5, etc.
```
    
## Building
```bash
SDK_DIR=../path/to/buildroot/sdk just build

# or for native testing:
just build-debug
```

Copy the resulting binary to the rootfs overlay (/usr/bin) in Buildroot's board directory.
