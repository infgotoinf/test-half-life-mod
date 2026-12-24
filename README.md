# Test Half-Life Mod

This mod uses [Portable Half-Life SDK](https://github.com/FWGS/hlsdk-portable).


## Build Instructions

### Linux
#### Prerequisites

You will need to have a (preferably rootless) Docker or Podman set up. And some other packages:

```shell
sudo apt install wget make unzip
```

#### Building

1. Edit `MOD_DIR` in the `Makefile` to use your "Half-Life" Steam folder.
1. Fetch Steam runtime, runtime docker and also map compile tools unziping them:
   ```shell
   make fetch-all-linux
   ```
1. Build steam runtime:
   ```shell
   make build-steam-runtime
   ```
1. Build mod and map:
   ```shell
   make build
   ```
1. Run the game:
   ```shell
   make run
   ```
   Then inside Half-Life console (\` key) type `map test-map`
