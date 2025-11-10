# spam
  This project aims to provide an alternative to current package managers. Spam is fast, small and easy to use.


# Build dependencies:
  - libgit2
  - libssl
  - libcrypto
  - libarchive
  - liblzma
  - libacl

Runtime dependencies:
  - (static)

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
Once compiled, you will need to synchronize/create your repository located in your ```.local``` directory. Simply run ```spam --sync``` and it's done.
Now you can compile your projects as long you add the package name, url and it's build instructions using ```spam -a type/name```.

Spam comes with a few build instructions from popular projects such as Raylib. But the idea here is for the user to choose wich one they would want to be available. Take a look inside 'instructions.h', and add yours to the list. Don't forget to synchronize it after.