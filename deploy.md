# Distributing a C Program

A guide for making a C program downloadable and usable by others.

---

## Option 1: Share source code (simplest)

People compile it themselves. They need a C compiler (usually `gcc` or `clang`,
often preinstalled on macOS/Linux).

1. Clean up the project (remove core dumps, editor backups like `sandbox.c~`,
   compiled headers like `.gch` files, etc.)
2. Add a proper `Makefile` so building is one command:

   ```makefile
   hello: hello.c
       gcc -O2 -Wall -o hello hello.c
   ```

3. Write a `README.md` with build instructions:

   ```bash
   git clone <your-repo>
   cd your-repo
   make
   ./hello
   ```

4. Push to GitHub — that alone makes it "downloadable."

**Downside:** non-technical users won't have a compiler or know how to use one.

---

## Option 2: Pre-built binaries (best for most people)

Compile the program yourself and upload the executables so users just download
and run.

- **Windows:** cross-compile or build in a Windows VM/CI:

  ```bash
  x86_64-w64-mingw32-gcc -O2 -o hello.exe hello.c
  ```

- **Linux:** build on an older distro (e.g., Ubuntu 20.04 in Docker) so glibc
  symbols aren't too new, or build **statically** with `gcc -static` to avoid
  library issues.

- **macOS:** must build on a Mac. Consider `clang -O2` and codesigning if you
  distribute outside the App Store.

Upload these to a **GitHub Release** (tag a version → attach files). That gives
you a download page for free.

---

## Option 3: Package managers (more reach, more work)

- **Linux:** a `.deb` package or Flatpak/Snap; AUR for Arch users
- **macOS:** Homebrew tap
- **Windows:** winget or Scoop manifest

Only worth it once the project is mature.

---

## Key considerations

- **Dependencies:** if you use libraries (e.g., raylib), either tell users to
  install them (`apt install libraylib-dev`) or link statically so the binary
  is self-contained.
- **License:** add an MIT/GPL/etc. license file — without one, people
  technically can't legally use it.
- **Cross-platform:** CI (GitHub Actions) can build Windows/Linux/macOS
  binaries automatically on every release.

---

## Recommendation

MIT license + clean `README.md` + `Makefile` + GitHub Release with a Windows
`.exe` and a Linux binary. That covers 95% of users.
