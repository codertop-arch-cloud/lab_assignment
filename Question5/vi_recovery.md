**Evaluation of vi recovery methods:**

- Swap files (.swp): vi makes these automatically while I type. If the system crashes, these files are still on the disk.
- Undo history / Registers: These are just stored in RAM. When the system crashes, all of this is completely lost, so it's not useful here.
- Backup files (~): This only saves the version from before I started editing, so any new changes I made before the crash won't be in there.
- Auto-recovery: This uses the swap file to recover the document.

**My proposed strategy:**
The most reliable strategy is to rely on the swap files and use vi's auto-recovery feature. 
Since undo history is lost on a crash and backup files don't have the newest changes, the swap file is the only thing that has the unsaved edits. Because vi updates the swap file in the background while I'm typing, it's very up-to-date. To recover, I would just run `vi -r config_file.txt`. It reads the `.swp` file and restores my unsaved work. Then I just have to type `:w` to save it for real.
