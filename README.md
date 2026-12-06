# QMK LOCAL

local configuration for my keyboards: Lily58 and Keyball39.

## setup

Create `.env` in the repository root and set the absolute path to `qmk_userspace/`.

```bash
echo "QMK_LOCAL_USERSPACE=$(pwd)/qmk_userspace" > .env
```

## compile

Firmware is built in Docker (`jonz94/qmk_firmware`).

### Lily58

```bash
docker compose run --rm -e KEYBOARD=lily58 -e KEYMAP=paraselene92 compile
```

Output: `qmk_userspace/lily58_rev1_paraselene92.hex`

### Keyball39

```bash
docker compose run --rm -e KEYBOARD=keyball/keyball39 -e KEYMAP=paraselene92 compile
```

Output: `qmk_userspace/keyball_keyball39_paraselene92.hex`

## flash

### Keyball39

Keyball39 uses a Pro Micro (ATmega32U4, `caterina` bootloader), so it can be flashed with `avrdude`.
Each half has its own MCU — flash both halves, one at a time.

1. Connect the USB cable to the half you want to flash.
2. Start waiting for the bootloader (it stays active for only ~8 seconds):

   ```bash
   cd qmk_userspace
   until ls /dev/ttyACM* >/dev/null 2>&1; do sleep 0.2; done; \
     avrdude -p atmega32u4 -c avr109 -P "$(ls /dev/ttyACM* | head -1)" \
     -U flash:w:keyball_keyball39_paraselene92.hex:i
   ```

3. Put the keyboard into bootloader mode, either:
   - press the reset button on the PCB (double-press on some boards), or
   - press `QK_BOOT`: hold the left thumb `Esc` key (layer 3) and press the bottom-left key (`Ctrl` position). This resets only the half connected via USB.
4. Done when `avrdude done. Thank you.` is shown.
5. Move the USB cable to the other half and repeat steps 2–4.

If you get a permission error on `/dev/ttyACM0`, make sure your user is in the `uucp` group (Arch Linux), or run `avrdude` with `sudo`.

## notes

- Only keyboards under `qmk_userspace/keyboards/` can be built, because that directory is mounted over the image's `/qmk_firmware/keyboards`.
- Built `.hex` files should not be committed.
