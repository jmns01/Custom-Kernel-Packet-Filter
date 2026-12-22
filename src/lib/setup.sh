#!/bin/bash

# This script sets up the packet filter environment by installing necessary dependencies and preparing the system.
echo "Setting up packet filter environment..."
echo "This script requires root privileges. It will update the package list, install necessary packages, and compile the packet filter module."
# Check if the script is run as root
if [ "$(id -u)" -ne 0 ]; then
    echo "This script must be run as root. Please use sudo."
    exit 1
fi
# Update package list
sudo apt-get update
#check if the required packages are already installed
if ! command -v dnstwist &> /dev/null; then
    echo "dnstwist is not installed. Installing..."
    sudo apt-get install -y dnstwist
else
    echo "dnstwist is already installed."
fi
# Check if the kernel headers are installed
if ! dpkg -l | grep -q linux-headers-$(uname -r); then
    echo "Linux headers for the current kernel are not installed. Installing..."
    sudo apt-get install -y linux-headers-$(uname -r)
else
    echo "Linux headers for the current kernel are already installed."
fi
# Check if gcc and make are installed
if ! command -v gcc &> /dev/null || ! command -v make &> /dev/null; then
    echo "gcc and/or make are not installed. Installing..."
    sudo apt-get install -y gcc make
else
    echo "gcc and make are already installed."
fi

if ! command --v flex &> /dev/null || ! command --v bison &> /dev/null; then
    echo "flex and/or bison are not installed. Installing..."
    sudo apt-get install -y flex bison
else
    echo "flex and bison are already installed."
fi

echo "Packet filter environment setup complete."
