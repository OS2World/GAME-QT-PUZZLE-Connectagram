# Connectagram for ArcaOS and OS/2 (Qt 6)

A word puzzle: unscramble crossing words.

* Original: https://github.com/gottcode/connectagram by Graeme Gott, version 1.3.10. Its own notes are in the README file.
* Licence: GPL version 3 or later (COPYING).
* **Alt+Enter** switches between full screen and window, **Ctrl+X** quits.
* Needs the `qt6-qtbase`, `qt6-qtbase-gui` and `libcx` packages.
* Build on ArcaOS with `compile.cmd` (needs `gcc-c++`, `make`, `qt6-qtbase-devel`).
* Tried only in an ArcaOS virtual machine.
* Run `gendata.cmd` once after building to make the word lists in `gamedata`.
