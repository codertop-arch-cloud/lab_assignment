# Question 5 Explanation

## Evaluation of `vi` Recovery Mechanisms

1. **Undo History (`u`):** Vi maintains an undo tree in memory. While powerful for reversing accidental edits during an active session, this history resides in volatile RAM. Therefore, it is entirely lost during a system crash and is **not** a valid recovery mechanism for this scenario.
2. **Registers:** These are memory buffers used for yanking (copying) and putting (pasting) text. Like the undo history, they are volatile and do not survive a system crash.
3. **Backup Files (`file~`):** Depending on configuration, vi can create a backup file containing the version of the file as it was *before* the current editing session started (or last saved). While this survives a crash, it does **not** contain any of the critical unsaved edits the developer made just prior to the crash.
4. **Swap Files (`.filename.swp`):** This is vi's built-in, continuous safety net. As the developer edits the file, vi periodically (and stealthily) flushes the unwritten buffer changes to a hidden swap file on the disk. This file persists after a crash.
5. **Auto-recovery (`vi -r`):** This is the interface for utilizing the swap file. By running `vi -r filename`, vi reads the orphaned swap file and replays the unsaved buffer changes, restoring the file almost exactly to the state it was in milliseconds before the crash.

## Proposed Reliable Strategy

The most reliable recovery strategy is **relying on the swap file via Auto-recovery**.

**Justification:**
If the system crashes before the developer can manually save (`:w`), the swap file (`.swp`) is the *only* mechanism that contains the incremental, unsaved modifications. Because vi updates the swap file automatically in the background (typically after a few seconds of no typing or after a specific number of characters), it offers a highly granular, up-to-date snapshot of the buffer.

**Recovery Steps:**
1. After the system reboots, the developer navigates to the directory containing the file.
2. They will execute: `vi -r critical_config.conf`
3. Vi will detect the swap file (e.g., `.critical_config.conf.swp`), replay the changes, and load the recovered buffer.
4. The developer must then immediately verify the contents and execute `:w` to permanently save the recovered changes to the actual file.
5. Finally, they can safely delete the leftover swap file (or vi will prompt them to do so).
