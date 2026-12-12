#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
frame=${1:-420}
if [[ ! $frame =~ ^(0|[1-9][0-9]{0,2})$ ]] || (( frame >= 900 )); then
    echo "Pass a frame number from 0 to 899." >&2
    exit 1
fi
./film "$frame" "$((frame+1))" | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -video_size 720x1280 -i - -frames:v 1 -update 1 "frame-$frame.png"
