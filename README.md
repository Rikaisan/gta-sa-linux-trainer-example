# GTA:SA Linux Trainer Example
This is a very barebones cli trainer that hooks into GTA San Andreas running under Wine/Proton; this project is meant to serve as an example on how to read and modify memory of a process (`memory` module), as well as how to patch its code (`process` module) while it's running.

This project was created for educational purposes only.

Check out the [complete version](https://github.com/Rikaisan/gta-sa-linux-trainer-rs) as well! It's made in Rust, so it could also serve as a guide on how to do the same thing using FFI.
# Considerations
1. Make sure GTA:SA is downgraded to version 1.0, you can do it using the [GTA SA Open Downgrader](https://github.com/xxanqw/gtasa-open-downgrader)
2. Make sure the game is NOT modded
3. Make sure to use the latest version of Proton-GE (GE-Proton11-16 at the time of writing this)

Previously you needed to disable ASLR for the game, but now it works even with ASLR enabled!
If you want to see the (simpler) version that requires you to turn off ASLR, check the `no-aslr` branch.