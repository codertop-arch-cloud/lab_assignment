# Question 1 Explanation

**Command Executed:** `./duplicate_handler.sh`

**Observation:**
The script successfully parsed the files in the `submissions/` directory. It calculated the MD5 hash for each file and compared them. Files with unique hashes were copied to the `backup/` directory, while duplicates were skipped. A report was generated in `report.txt`, and any system errors during the run were appended to `error.log`.

**Justification of Tools Used:**
1. **Linux Commands:**
   - `md5sum`: Used to reliably generate a unique hash based on file contents rather than filenames, correctly identifying true duplicate submissions.
   - `grep -q`: Used to silently search the hash file to see if a file's signature had already been processed.
   - `mktemp`: Used to create a safe temporary file to store hashes during the script's execution.
2. **Redirection Operators:**
   - `2>> "$ERROR_FILE"`: Appends standard error (file descriptor 2) to the error log, fulfilling the requirement to store error messages separately without interrupting the script.
   - `>` and `>>`: Used to write and append the final statistics to `report.txt`.
3. **File Handling:**
   - A `for` loop `for file in "$SUBMISSIONS_DIR"/*` safely iterates over files.
   - `[ -f "$file" ]` ensures that only regular files (not directories or symlinks) are processed and backed up.
