# Ambiente di sviluppo

Verificato il 12/12/2026 sul container di sviluppo (Ubuntu 24.04.5, x86_64, 4 core, 15 GB RAM).

| Strumento | Versione | Note |
|---|---|---|
| SGDK | 2.12 (commit d63c5bd, 21/11/2026) | `/home/user/sgdk`, librerie ricompilate con il compilatore Linux |
| Compilatore m68k | GCC 13.3 (`gcc-m68k-linux-gnu` di Ubuntu) | wrapper `/opt/sgdk-bin/m68k-sgdk-gcc` |
| sjasm, bintos, convsym, xgmtool | compilati dai sorgenti SGDK | `/opt/sgdk-bin`, `$GDK/bin` |
| Java | OpenJDK 21 | per rescomp, sizebnd, xgm2tool |
| Genesis Plus GX | core libretro | `/opt/gpgx/genesis_plus_gx_libretro.so`, usato da `tools/mdshot.py` |
| BlastEm | 0.6.3 (apt) | `/usr/games/blastem`, eseguito su Xvfb da `tools/blastem_shot.sh` |
| Python | 3.13 + numpy + Pillow | strumenti di conversione e test |
| Blender | 4.0.2 | eventuale pipeline 3D → pixel art |

Non disponibile: Aseprite (commerciale). Le risorse si scambiano come PNG indicizzati, che Aseprite esporta.

## Wrapper del compilatore
```sh
#!/bin/sh
exec m68k-linux-gnu-gcc -mstrict-align -fno-store-merging -fno-pie -fno-stack-protector \
  -fno-asynchronous-unwind-tables "$@" -no-pie -Wl,--build-id=none -Wl,-z,noexecstack
```

## Reinstallazione da zero
Lo script `installa-sgdk.sh` del progetto MOLO 9 (repository `molo9`) ricrea tutto: pacchetti apt
(gcc-m68k-linux-gnu, binutils-m68k-linux-gnu, cmake, default-jre, blender, python3-numpy, python3-pil),
clone di SGDK, compilazione di sjasm/bintos/convsym/xgmtool e delle librerie. In più: `apt-get install blastem xvfb imagemagick`.
