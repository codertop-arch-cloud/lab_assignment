**Commands used:**
`./duplicate_handler.sh`

**What I did and observed:**
I wrote a bash script that goes through the submissions folder. I used `md5sum` because just checking file names isn't enough to find actual duplicates. I noticed that when the script runs, it checks each hash against a temporary file using `grep`. If it hasn't seen the hash before, it uses `cp` to copy it to the backup folder. All the errors are sent to `error.log` using `2>>` so they don't mess up the screen output. At the end, it prints the stats and redirects them to `report.txt` using `>` and `>>`.
