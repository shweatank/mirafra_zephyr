# Zephyr v4.2.0 optional Rust module
The pinned language guide documents these commands:
```sh
west config manifest.project-filter +zephyr-lang-rust
west update zephyr-lang-rust
```
Inspect modules/lang/rust/samples and etc/platforms.txt. Choose a supported sample and target, install its required Rust target and clang/bindgen prerequisites, then follow that sample README. CONFIG_RUST=y and rust_cargo_application() are part of the documented integration. The package name is rustapp and library type staticlib in the documented example. Record the module SHA selected by west.yml.
No Rust toolchain build was performed here. C FFI wrappers must explicitly establish null/length/alignment/lifetime/ownership/thread-safety invariants before being exposed as safe Rust APIs.
