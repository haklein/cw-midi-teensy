# MIDI Smoke Test (ALSA)

## List ALSA MIDI devices

```bash
./test/midi/list_devices.sh
```

## Monitor incoming MIDI events

1. Run the monitor script and pick the Teensy client:port from the list.
2. Press/release the paddle keys and watch Note On/Off events.

```bash
./test/midi/monitor.sh
```

## Notes

- Requires `alsa-utils` (`aseqdump`).
- Teensy must be in USB MIDI mode (this project uses `-DUSB_MIDI`).
