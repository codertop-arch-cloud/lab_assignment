# Question 4 Explanation

**Command Pipeline Designed:**
```bash
tail -f /var/log/syslog 2>/dev/null | grep --line-buffered "ERROR" | tee -a error_report.log
```
*(Note: Replace `/var/log/syslog` with your specific target log file.)*

**Observation:**
When executing this command pipeline, any new lines added to the target log file are instantly evaluated. If the line contains the word "ERROR", it is printed directly to the terminal for real-time monitoring, and simultaneously appended to the `error_report.log` file. Standard output and errors from `tail` (such as file not found or permission denied) are suppressed.

**Explanation of Efficiency & Commands:**
- **`tail -f`:** The `-f` (follow) flag makes `tail` run continuously, actively waiting for and outputting new lines appended to the log file in real-time, fulfilling the "display newly added log entries" requirement.
- **`2>/dev/null`:** This redirects standard error (file descriptor 2) to the `/dev/null` device (the black hole of Linux). This satisfies the requirement to "suppress unnecessary output" (e.g., if the log file momentarily disappears or rotates, we don't want error spam).
- **`|` (Pipe):** Takes the real-time standard output from `tail` and feeds it directly into the standard input of `grep`. This creates an efficient, in-memory stream of data between the two processes.
- **`grep --line-buffered "ERROR"`:** Filters the incoming stream, only allowing lines containing "ERROR" to pass through. `--line-buffered` is crucial here; it forces `grep` to flush its output buffer every time it sees a newline, preventing the pipeline from stalling and ensuring the display remains truly real-time.
- **`tee -a error_report.log`:** Takes the filtered error lines from `grep`, displays them to standard output (the administrator's screen), and simultaneously appends (`-a`) them to the separate `error_report.log` file, fulfilling both the display and report maintenance requirements.
