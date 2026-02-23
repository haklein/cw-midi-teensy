#!/usr/bin/env bash
set -euo pipefail

if ! command -v aseqdump >/dev/null 2>&1; then
  echo "aseqdump not found. Install alsa-utils." >&2
  exit 1
fi

echo "Available ALSA MIDI ports:"
aseqdump -l

echo
read -r -p "Enter client:port to monitor (e.g. 20:0): " PORT

echo "Monitoring $PORT ... Press Ctrl+C to stop."
aseqdump -p "$PORT"
