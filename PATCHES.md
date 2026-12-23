# Changes from upstream

This is the Asciiverse packaging of [FrobTADS](https://github.com/realnc/frobtads),
the TADS 2 and TADS 3 interpreter for Unix terminals by Nikos Chantziaras,
on the TADS virtual machines by Michael J. Roberts. It is built from
upstream's v2.0 tag (commit 934b0e4, May 2021), its latest release.
Upstream is the `upstream` remote; the `asciiverse` branch carries the
changes below.

Upstream's `master` has five later commits (to June 2022: an input log
switch, relative paths for log and replay files, a longer `OSFNMAX`, a
THANKS update). None is needed here, so they are not included.

## Licence

FrobTADS is under the TADS 3 Freeware Source Code License (`doc/COPYING`,
`tads3/LICENSE.TXT`); the TADS 2 VM under the TADS 2 one
(`tads2/LICENSE.TXT`). They allow copying and giving the software away,
provided the licence and copyright notice go with every copy; they forbid
collecting a fee for it, or including it with any software that is sold;
and they allow changes only for porting TADS to a system, with each port
asked to carry its maintainer's contact details. Our changes are build and
platform fixes, and every archive and package carries the licences plus a
NOTICE naming this repository and packages@asciiverse.sh. No SPDX
identifier exists for these licences.

## Code

1. **Build without libcurl when networking is off** (`tads3/unix/osnetunix.h`):
   the header included `<curl/curl.h>` without using it, so
   `ENABLE_TADSNET=OFF` still failed for lack of the curl headers. The curl
   code lives in `osnetunix.cpp`, which includes the header itself and is
   only built with networking.
2. **Keep TADS 3 files in the current directory with `--no-chdir`**
   (`src/frobtadsapp.cc`): the T3VM resolves file names, saved games
   included, against the game's directory unless given a file directory,
   so `-d` changed nothing for TADS 3 games and they still saved next to
   the game file. With `-d`, frob now passes the current directory as the
   VM's file directory, which is also its file safety sandbox. TADS 2 games
   already worked this way. Story titles use this to keep saves outside
   the install folder, which av replaces on updates.

3. **Case-insensitive compares that read past their buffers**
   (`src/missing.cc`, since v2.0-av.4): the fallback `stricmp()` copied
   both strings, lowercased, into buffers of `strlen()` bytes, with no room
   for the terminating `'\0'` and filled only up to the shorter string,
   then compared them with `strcmp()`, which read uninitialised heap past
   their ends (`strnicmp()` the same with `n` bytes). The fallbacks are
   compiled where the C library has neither `stricmp()` nor `strcasecmp()`,
   as on Windows x64 with clang and UCRT: there `"us-ascii"` came out
   unequal to `"us-ascii"` whenever the heap held different bytes after the
   two copies, so TADS 3 loaded no character map at all, not even its
   built-in ASCII one, and crashed with an access violation printing its
   "no mapping file" warning (`vm_init_base`, `tads3/vminit.cpp`;
   `CVmFormatter::buffer_char` on a null `G_cmap_to_ui`). Every TADS 3 game
   failed at once; under a debugger Windows' debug heap filled both
   buffers alike and it ran. Both now compare in place, character by
   character.
4. **Windows** (since v2.0-av.2, x64 and ARM64): applied by the build
   script on Windows only, from `asciiverse/frobtads-windows.patch`, so
   the Unix builds and this checkout are unchanged. No `S_IFLNK` checks
   where Windows has no symbolic links; `osifcnet.h` takes its thread and
   event classes from `asciiverse/frobtads-osnetwin.h` (copied in as
   `tads3/unix/osnetfrobwin.h`: a one-thread counter, a mutex that does
   nothing and an event, enough for the VM without TADS networking, which
   the header refuses); the time zone code uses `_timezone` and `_tzname`;
   two debug casts go through `intptr_t` (Windows' `long` is 32 bits);
   `osportable.cc` uses `_mkdir`, `stat`, and file attributes from the
   mode bits; and `os_gen_temp_filename`, `os_mkdir` and `os_rmdir` are
   left to `osnoui.c`, which has them on Windows.

## Build

- No TADS networking (`ENABLE_TADSNET=OFF`), so no libcurl. That loses
  the HTTP client and server functions a TADS 3 game can import
  (`tads-net`), which only games built for the TADS Web UI use; those do
  not run in a terminal interpreter anyway. Console games, I Am Prey
  among them, import no `tads-net` functions.
- No compilers (`tadsc`, `t3make`): only the interpreter, `frob`.
- Windows: in MSYS2 with clang (UCRT64 for x64, CLANGARM64 for ARM64;
  frob built by UCRT64's gcc crashed starting I Am Prey, an access
  violation, while the clang build ran it)
  with Ninja, against PDCurses 3.9 (`PDC_WIDE PDC_FORCE_UTF8`,
  `asciiverse/win-pdcurses.sh`), linked statically, with
  `asciiverse/win-compat.h` (the POSIX calls MinGW lacks) included first.
- Charsets: frob defaults to `us-ascii` output; the VM's built-in ASCII
  map turns curly quotes, dashes and accented letters into plain
  equivalents, so no charmap files (`cmaplib.t3r`) are shipped. Non-ASCII
  input does not work (upstream notes Unicode output as unimplemented).

## Packaging (new files)

- `asciiverse/build-frobtads.sh`: clones upstream's v2.0 at its pinned
  commit, applies the two changes above (carried in the script as diffs,
  so story titles can copy the script alone), and builds a fully static
  Linux binary in Alpine, or a macOS binary that links only the system's
  ncurses (the script fails otherwise). Leaves `build/frob`, the licences
  and `build/NOTICE`. The release workflow checks that the patched clone
  is identical to this repository.
- `asciiverse/nfpm.yaml`: .deb, .rpm, .apk and Arch packages named
  `frobtads-asciiverse` (they conflict with a distribution's own
  frobtads). No menu entries.
- `asciiverse/frobtads.cast`: the catalog preview, I Am Prey's opening.
- `.github/workflows/release.yml`: builds all of it on a tag.

## Not built

- frobd (the debugger build), tadsc and t3make.

## Ours

- **How to play it, at the top of README.** A short note on installing and
  starting it with av, or from a release archive; the original text follows
  unchanged.
