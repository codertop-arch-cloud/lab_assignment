**Command Executed:**
`tail -f /var/log/syslog 2>/dev/null | grep --line-buffered "ERROR" | tee -a error_report.log`

**What I did and observed:**
I ran this pipeline to monitor a log file in real-time. I used `tail -f` which outputs new lines as they get added. The `2>/dev/null` part suppresses any error messages (like permission denied) so it doesn't clutter the screen. I piped that into `grep` to filter for "ERROR". The `--line-buffered` flag is really important here because it makes sure grep pushes the output immediately instead of waiting for a chunk of data. Lastly, `tee -a` takes that output and shows it on my screen while also appending it to `error_report.log`.
