#!/bin/bash
g++ -o main src/main.cpp src/image.cpp

COLUMNS=${1:-200}
SOURCE=${2:-img/dolphin_seam_carving_original.jpg}
OUTPUT=${3:-output.jpg}

./main "$COLUMNS" "$SOURCE" "$OUTPUT" "${@:4}"
