#!/bin/bash

IP_FILE="ipgen/ip.txt"
MODULE="ip_filter.ko"

if [ ! -f "$IP_FILE" ]; then
    echo "IP file not found!"
    exit 1
fi

IPS=$(paste -sd, "$IP_FILE")
sudo insmod $MODULE block_ips="$IPS"