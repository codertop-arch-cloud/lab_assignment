#!/bin/bash

# Question 1: Duplicate Submission Handler
# This script identifies duplicate files in a submissions directory,
# backs up unique files, and generates a report.

SUBMISSIONS_DIR="submissions"
BACKUP_DIR="backup"
REPORT_FILE="report.txt"
ERROR_FILE="error.log"

# Create directories if they don't exist, redirecting any errors to error.log
mkdir -p "$SUBMISSIONS_DIR" "$BACKUP_DIR" 2>> "$ERROR_FILE"

# Initialize variables
total_files=0
duplicate_count=0
backed_up_count=0

# Clear previous report and errors
> "$REPORT_FILE"
> "$ERROR_FILE"

# Temporary file to store md5 hashes of processed files
HASH_FILE=$(mktemp)

echo "Processing submissions..."

# Iterate over all files in the submissions directory
for file in "$SUBMISSIONS_DIR"/*; do
    if [ -f "$file" ]; then
        total_files=$((total_files + 1))
        
        # Calculate MD5 hash to identify unique content. Error messages are appended to error.log
        hash=$(md5sum "$file" 2>> "$ERROR_FILE" | awk '{print $1}')
        
        # Check if the hash already exists in our temporary hash list
        if grep -q "^$hash$" "$HASH_FILE"; then
            duplicate_count=$((duplicate_count + 1))
            echo "Duplicate found: $(basename "$file")"
        else
            # Unique file found, add hash to list and back it up
            echo "$hash" >> "$HASH_FILE"
            cp "$file" "$BACKUP_DIR/" 2>> "$ERROR_FILE"
            backed_up_count=$((backed_up_count + 1))
        fi
    fi
done

# Cleanup temporary hash file
rm -f "$HASH_FILE"

# Generate the final report
{
    echo "--- Processing Report ---"
    echo "Total files processed: $total_files"
    echo "Duplicated files: $duplicate_count"
    echo "Backed up (unique) files: $backed_up_count"
} > "$REPORT_FILE"

echo "Done! Report generated at $REPORT_FILE."
cat "$REPORT_FILE"
