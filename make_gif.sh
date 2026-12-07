#!/bin/bash
# Turn recorded frames into a GIF.
# Usage: ./make_gif.sh [frames_dir] [output.gif] [plate]
#   frames_dir  folder containing frame_0000.png, ... (default: frames)
#   output.gif  output file name                      (default: chladni.gif)
#   plate       optional: crop to the 700x700 plate area, dropping the slider/text UI

FRAMES_DIR="${1:-frames}"    # 1st argument, or "frames" if you give none
OUT="${2:-chladni.gif}"      # 2nd argument, or "chladni.gif" if you give none
FILTER="fps=20,scale=500:-1:flags=lanczos"   # 20 fps, resize to 500px wide

if [ "$3" = "plate" ]; then  # if the 3rd argument is the word "plate"...
    FILTER="crop=700:700:0:0,$FILTER"   # ...crop to the top 700x700 (the plate, no UI)
fi

ffmpeg -y -framerate 30 -i "$FRAMES_DIR/frame_%04d.png" \
  -vf "$FILTER,split[s0][s1];[s0]palettegen[p];[s1][p]paletteuse" \
  "$OUT"