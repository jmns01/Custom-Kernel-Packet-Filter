#!/bin/bash

PATH_TO_SCRIPT="$(dirname "$(realpath "$0")")"
OUTPUT_FILE_IP="$PATH_TO_SCRIPT/../logs/ip_filter.log"
OUTPUT_FILE_MAC="$PATH_TO_SCRIPT/../logs/mac_filter.log"
OUTPUT_FILE_PORT="$PATH_TO_SCRIPT/../logs/port_filter.log"

mkdir -p "$(dirname "$OUTPUT_FILE")"

dmesg |
    grep --line-buffered "\[ip_filter\]" | sort -u > "$OUTPUT_FILE_IP"

dmesg |
    grep --line-buffered "\[mac_filter\]" | sort -u >> "$OUTPUT_FILE_MAC"

dmesg |
    grep --line-buffered "\[port_filter\]" | sort -u >> "$OUTPUT_FILE_PORT"
