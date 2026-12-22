#!/bin/bash

# domains.txt should contain all the domains you want to block
DOMAINF="domains.txt"
IPF="ip.txt"

# clear the ip file to not overwrite it
> "$IPF"

while IFS= read -r domain ||  [ -n "$domain" ]; do
    # Skip empty lines or lines starting with #
    [[ -z "$domain" || "$domain" =~ ^# ]] && continue
    ips=$(dig +short A "$domain" | grep -Eo '([0-9]{1,3}\.){3}[0-9]{1,3}')
    # Append to the output file
    if [[ -n "$ips" ]]; then
        echo "$ips" >> "$IPF"
    else
        echo "Could not resolve: $domain" >&2
    fi
done < "$DOMAINF"

sort -u "$IPF" -o "$IPF"

echo "Resolved IPs saved to $IPF"
