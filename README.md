![screenshot](https://codeberg.org/m4ya/spam/src/commit/dc360c7cbba745b606c0bba31d68fe066d53da0c/assets/spam-logo.png)
# spam
  This project aims to provide an alternative to current package managers. Spam is fast, minimal and easy to use.


# Build dependencies:
  - libgit2
  - libssl
  - libcrypto
  - libarchive
  - liblzma
  - libacl

# Build

```
make
```
or
```
gcc nob.c -o nob
./nob
```

# Usage
Once compiled, you will need to synchronize/create your repository located in your ```.local/spam``` directory. Simply run ```spam --sync src/instructions.h``` (point to your instructions.h) and it's done. To build, pick packages using ```spam -a [type/name ...]```.
Now you can compile your projects as long you have the package name, url and it's build instructions.

Spam comes with a few build instructions from popular projects such as Raylib. But the idea here is for the user to choose which one they would want to be available. Take a look inside 'instructions.h', and add yours to the list. Don't forget to synchronize it after.
