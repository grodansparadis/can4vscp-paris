# Changes in can4vscp-paris

Every change that goes into a release is listed here, newest release first.
Add each change under **Unreleased** when it is made. When a release is
tagged, rename **Unreleased** to the version and date, and start a new
**Unreleased** section above it.

## Unreleased

- Documentation: removed docs/start.md, an old start page with broken links that was not in the menu
- Documentation: replaced dead links and restored missing pictures

## v1.2.0 - 2026-12-09

- Build with XC8 v4.00 (was XC8 1.21). The peripheral library (plib) is not part of newer XC8 versions: the Timer0, data EEPROM and other functions the firmware used are now in xc8-compat.c. They do what the plib functions did, with the same constants
- The interrupt routine is now at the high priority vector (0x808 behind the bootloader). Interrupt priorities are not enabled, so all interrupts go there; before, the routine was at the low priority vector and was reached by running through empty flash
- On the PIC18F26K80 the ECAN receive flags are read from PIR5 (the PIC18F2580 has them in PIR3)
- vscp-firmware.c and its headers are taken from vscp-firmware/src (the common folder was renamed); the old vscp-firmware/pic/common folder is no longer on the include path, because its inttypes.h conflicts with the compiler's
- Fixed firmware bugs: pulse/protection timers loaded from the wrong registers (relay 5 at start, relay 0 for relay 1, one register per relay instead of two), pulse timer reload for relay 0 only, class mask bit 8, per-relay zone checks ignored 255 and short events, decision-matrix CAN filter read from the wrong EEPROM and built wrongly.
- Corrected spelling in documentation, MDF and comments, the CAN4VSCP bus name and mailto links.
- Updated license to CERN (77ec0a4)
- Formatted (7c5c630)
- Fixed some missing links due to repositoruy name change (37c50b5)
- Fixed link to issues (f804d44)
- Changed license to MIT (c9b001f)
- Added design-files folder (f6682c2)
- Updated manual date/version (667a995)
- Fixed invalid references (dbdd930)
- Added history marker (cb533c7)
- Fixed path for OHSW image (4ffb14d)
- Fixed path to latest MDF (0080854)
- Added shorthand info about files (97d357b)
- Adopted to latest VSCP firmware (46c8888)
- Converted schema to kicad (9818919)
- Mention Pic 18F now (a87a210)
- Updated reference module info (1e07219)
- Updated README with OSH logo (8a5590d)
- Set correct version (0224ba1)
- Moved docs from dokiwiki to markdown (docsify) (2842511)
- Initial manual (52c598a)
- Added vanilla docsify files (662e0f1)
- Added raw docs from wiki (6d22ddb)
- Fixed description of bits for action parameters (8f689e1)
- Updated firmware (f3e9f37)

## v1.1.6 - 2020-05-15

- init timer is now 2500 ms instea dof 250 ms (5b5e134)
- Added stock pictures (e12120f)
- Added new link to bit timing (5e6bd4c)
- work (106ab9d)
- RA4 set to input to prevent collision with VCAP circuits in PIC18F2580. Brown out raised to maximum (3V & 4.6V). Valuable input from Anders Forsgren, AJE Electronics AB. (093bdd9)
- 2016-04-11 AKHE - vscp_getMatrixInfo nw use the pointer supplied by the framework. (b238444)
