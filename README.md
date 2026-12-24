# Test Half-Life Mod [![Build Status](https://github.com/infgotoinf/test-half-life-mod/actions/workflows/build.yml/badge.svg?branch=master)](https://github.com/infgotoinf/test-half-life-mod/actions/workflows/build.yml) [![Windows Build Status](https://ci.appveyor.com/api/projects/status/github/infgotoinf/test-half-life-mod?svg=true)](https://ci.appveyor.com/project/a1batross/hlsdk-portable)

This mod uses [Portable Half-Life SDK](https://github.com/FWGS/hlsdk-portable).


## Build Instructions

### Linux
#### Prerequisites

You will need to have a (preferably rootless) Docker or Podman set up. And some other packages:

```shell
sudo apt install wget make
```

#### Building

TODO: Add steps to build the map

1. Edit `MOD_DIR` in the `Makefile` to use your "Half-Life" Steam folder.
1. Fetch Steam runtime and runtime docker, and build it:
   ```shell
   make fetch-runtime-gz && make fetch-runtime-docker && make build-steam-runtime
   ```
1. Build:
   ```shell
   make build
   ```
1. Run the game:
   ```shell
   make run
   ```
   Then inside Half-Life console ('\`' key) type `map ...`
