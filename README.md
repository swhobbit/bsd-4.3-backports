# bsd-4.3-backports
Backports/recreations of modern utilities useful on emulated `BSD 4.3`
systems

- `date` sets the current date in the 21st century. 
  This version corrects the Y2K bug which prevents setting the current date being after 1999. This version also has a custom version of `strftime` to support the command `date +"format"` option.

  This is the only program in this collection which installs in its **original** location on `BSD 4.3` (to make accessible it at boot). 
- `df` displays free disk space.  The program is based on the version in the original `BSD 4.3` Distribution, but this supports both the `-h` and the `-m` options for better display formats.

  **Note**: `df` is best installed in `/usr/local/bin`, which in turn should be added to the front of your path.
- `host` Look up a an Internet host by name or IPv4 address.
- `id` Reports the current or specified user name, numeric id, and the name & numbers of the groups the user is member of.
- `less` the improved pager to replace `more`.
- `ntp` Network Time Protocol.  This is the client (`ntp`) only, as the implementation of the daemon (`ntpd`) requires implementing the `sysctl` interface, which was not added until `BSD 4.4`.
- `resize` Updates the idea of the window's size when using terminal emulators supporting `VT-100`/`xterm` and later later terminal types.  
It and `xtitle` are *not* supported under `VT-52` emulation.
- `sudo` Executes single command as superuser, or (with the wrapper program `wrapsudo` to support the newer `-s` option) opens a shell as superuser.
- `tcsh` Enhanced csh which adds filename, command completion and command line editing concepts borrowed from the `TENEX` operating system.  
(The `tcsh` command line supports for scrolling to previous commands in the history list. *Hallelujah!*)
- `top` displays sorted information about active processes
- `xtitle` sets the window title text when using terminal emulators supporting `VT-100`/`xterm` and later later terminal types.  
It and `resize` are *not* supported under `VT-52` emulation.

Most of these programs are backports of OSS programs written in 1980s or soon after, and each have their own specfic license.

Many programs (like `BSD 4.3` itself) are obsolete in modern environments, but do the job in the target `BSD 4.3` environment. 
