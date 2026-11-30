#!/bin/bash

find . -type d | sort | while IFS= read -r dir; do
    echo "======= $(basename "$dir") ========"

    find "$dir" -maxdepth 1 -type f -name "*.txt" \
        -exec cat {} \;

    echo
done