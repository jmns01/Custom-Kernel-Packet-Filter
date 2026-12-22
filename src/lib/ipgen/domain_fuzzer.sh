#!/bin/bash

# PRE: dnstwist is required to run this program. Please install it:
# apt install dnstwist
# Tool that, given a domain, generates similar looking domains


DOMAIN=$1

if [ -z "$DOMAIN" ]; then
    echo "Usage: $0 domain.com"
    exit 1
fi

OUTPUT="domains.txt"

#dnstwist --registered "$DOMAIN" | awk '{print $1}' | grep -v '^Domain$' >> "$OUTPUT"


# Run dnstwist and:
# - skip header (NR > 1)
# - filter lines where IP field ($3) is not "-" (i.e. domain resolves)
# - exclude the original domain ($2 == $DOMAIN)
# - print only the domain name ($2)
#dnstwist --registered "$DOMAIN" | awk -v orig="$DOMAIN" '
#    NR > 1 && $3 != "-" && $2 != orig { print $2 }
#' >> "$OUTPUT"

echo "Generating similar domains for $DOMAIN..."

dnstwist -r "$DOMAIN" | grep -E '([0-9]{1,3}\.){3}[0-9]{1,3}' | awk -v orig="$DOMAIN" '$2 != orig && $3 != "-" && $2 ~ /\./ { print $2 }' >> "$OUTPUT"

echo "Sorting and removing duplicates..."

sort -u "$OUTPUT" -o "$OUTPUT"

echo "Results added to domains.txt"
