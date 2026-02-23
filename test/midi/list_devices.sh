#!/usr/bin/env bash
set -euo pipefail

if ! command -v aseqdump >/dev/null 2>&1; then
  echo "aseqdump not found. Install alsa-utils." >&2
  exit 1
fi

aseqdump -l
