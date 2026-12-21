# rcheevos (hashing subset)

These files are an unmodified copy of a subset of
[rcheevos](https://github.com/RetroAchievements/rcheevos), the official
RetroAchievements library.

- Version: the upstream commit is in `VERSION`.
- Purpose: compute the RetroAchievements hash of the DS ROM in the ARM9 loader,
  with `rc_hash_generate_from_file(hash, RC_CONSOLE_NINTENDO_DS, path)`, so
  that the hash is exactly the one used by RetroAchievements.

## Updating

Do not edit these files. They are copied from the rcheevos submodule of the
[nds-RA-for-3DS](https://github.com/Japaro6/nds-RA-for-3DS) repository by
`tools/sync-rcheevos.sh sync`, which holds the list of copied files and
writes `VERSION`. `tools/build-nds-bootstrap.sh` runs
`tools/sync-rcheevos.sh check` and stops if the copy is out of date.

## Build options

`retail/arm9/Makefile` adds `rcheevos/src/hash` and `rcheevos/src/util` to
`SOURCES`, `rcheevos/include` to `INCLUDES`, and defines:

- `RC_HASH_NO_DISC`
- `RC_HASH_NO_ZIP`
- `RC_HASH_NO_ENCRYPTED`

They disable the CD, zip and encrypted ROM hashing code, whose source files
are not copied here. Only cartridge ROM hashing is built.

## Licenses

- rcheevos is under the MIT license, see `LICENSE` in this folder.
- `src/util/md5.c` and `src/util/md5.h` are by L. Peter Deutsch,
  Copyright (C) 1999-2002 Aladdin Enterprises, under the license written at
  the top of both files.
