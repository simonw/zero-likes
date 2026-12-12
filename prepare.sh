#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
bash build.sh
ffmpeg -loglevel error -y -start_number 0 -i render/%d.png -frames:v 6 -pix_fmt rgb24 -f rawvideo render/photos.rgb
ffmpeg -loglevel error -y -start_number 0 -i render/title%d.png -vf 'format=gbrap,premultiply=inplace=1,format=rgba' -pix_fmt rgba -f rawvideo render/text.rgba
