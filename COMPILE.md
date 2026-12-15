## Building (Linux only)

Requires GCC 11 or later (C++17) and CMake.

```bash
mkdir build && cd build
cmake -DZLIB_IMPLEMENTATION=zlib-ng -DUSE_JPEGLS=ON -DUSE_OPENJPEG=GitHub ..
make
```

The binary is `build/bin/dcm2niix`. Useful CMake options: `-DZLIB_IMPLEMENTATION=Miniz|System|Cloudflare|zlib-ng|Custom`, `-DUSE_OPENJPEG=OFF|GitHub|System`, `-DUSE_JPEGLS=ON|OFF`, `-DUSE_TURBOJPEG=ON|OFF`, `-DUSE_ZSTD=ON|OFF`, `-DBATCH_VERSION=ON`.

### Makefile build

```bash
cd console
make                # default: bundled miniz, no OpenJPEG
ZLIB=1 make         # system zlib
JPEGLS=1 make       # JPEG-LS (CharLS)
ZSTD=1 make         # Zstandard
make debug          # unoptimized
make sanitize       # AddressSanitizer
```

The source files are `main_console.cpp nii_foreign.cpp nii_dicom.cpp jpg_0XC3.cpp ujpeg.cpp nifti1_io_core.cpp nii_ortho.cpp nii_dicom_batch.cpp dicom_fragments.cpp`.

### Stack size

Linux ignores linker stack flags; large series can need `ulimit -s` or the built-in `setrlimit` workaround.
