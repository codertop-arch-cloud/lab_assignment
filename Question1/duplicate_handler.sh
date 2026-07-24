#!/bin/bash

# set up directories
mkdir -p submissions backup 2>> error.log

# clear old files
> report.txt
> error.log

total=0
dups=0
saved=0

# temp file for hashes
tmp=$(mktemp)

for f in submissions/*; do
    if [ -f "$f" ]; then
        total=$((total + 1))
        
        # get hash and save errors
        h=$(md5sum "$f" 2>> error.log | awk '{print $1}')
        
        if grep -q "^$h$" "$tmp"; then
            dups=$((dups + 1))
            echo "Found duplicate: $(basename "$f")"
        else
            echo "$h" >> "$tmp"
            cp "$f" backup/ 2>> error.log
            saved=$((saved + 1))
        fi
    fi
done

rm -f "$tmp"

echo "Total files processed: $total" > report.txt
echo "Duplicated files: $dups" >> report.txt
echo "Backed up (unique) files: $saved" >> report.txt

cat report.txt
