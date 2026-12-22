#!/bin/bash

# This script generates similar looking domains using dnstwist, resolves their ip and stores the later in a file.
# Internal use: fuzzes domains (domain_fuzzer.sh) and then resolves IP (ipgen.sh)
# Options:
# -a : Add a single domain to the list.
# -f : Fuzz the given domain to generate similar domains.
# -r : Resolves the domains to their IP addresses.
# -h : Show help message.
# -o : Output file to store the results (default: domains.txt).
# Usage: ./ipadd.sh domain.com

OUTPUT="domains.txt"
ADD_SINGLE=false
RESOLVE=false
FUZ=false

while getopts "afro:h" opt; do
    case $opt in
        a) ADD_SINGLE=true ;;
        f) FUZ=true ;;
        r) RESOLVE=true ;;
        o) OUTPUT="$OPTARG" ;;
        h) 
            echo "Usage: $0 [-a] [-f] [-r] [-o output_file] <domain.com>"
            echo "Options:"
            echo "  -a : Add a single domain to the list."
            echo "  -f : Fuzz the given domain to generate similar domains."
            echo "  -r : Only resolves the domains to their IP addresses."
            echo "  -o : Output file to store the results. (default: domains.txt)"
            echo "  -h : Show this help message."
            echo "Example:"
            echo "  $0 -f example.com"
            echo "  $0 -a example.com"
            echo "  $0 -r"
            exit 0 ;;
        *) 
            echo "Invalid option: -$OPTARG" >&2
            exit 1 ;;
    esac
done

shift $((OPTIND - 1))
DOMAIN="$1"


if { [ "$ADD_SINGLE" = true ] || [ "$FUZ" = true ]; } && [ -z "$DOMAIN" ]; then
    echo "Usage: $0 [-a] [-f] [-r] [-o output_file] <domain.com>"
    exit 1
fi

if [ "$ADD_SINGLE" = true ]; then
    echo "Adding single domain: $DOMAIN"
    echo "$DOMAIN" >> "$OUTPUT"
fi

if [ "$FUZ" = true ]; then
    echo "Fuzzing domain: $DOMAIN"
    if ! command -v dnstwist &> /dev/null; then
        echo "dnstwist command not found. Please install it to generate similar domains."
        exit 1
    fi
    dnstwist -r "$DOMAIN" | grep -E '([0-9]{1,3}\.){3}[0-9]{1,3}' | awk -v orig="$DOMAIN" '$2 != orig && $3 != "-" && $2 ~ /\./ { print $2 }' >> "$OUTPUT"
fi

if [ "$RESOLVE" = true ]; then
    echo "Resolving all domains in $OUTPUT to their IP addresses..."

    if [ ! -f "$OUTPUT" ]; then
        echo "Output file $OUTPUT does not exist. Please create it first."
        exit 1
    fi

    bash ./ipgen.sh
fi

echo "Sorting and removing duplicates..."
sort -u "$OUTPUT" -o "$OUTPUT"

echo "Results added to $OUTPUT"
echo "Done."