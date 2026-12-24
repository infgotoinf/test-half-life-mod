.PHONY: fetch-all-linux fetch-runtime-gz fetch-runtime-docker fetch-zhlt-windows fetch-zhlt-linux \
	build-steam-runtime build build-map run


BUILD_TYPE ?= Debug
# BUILD_TYPE ?= Release
MOD_NAME   ?= test-mod
MAP_FILE   ?= test-map.map
MOD_DIR    ?= ~/.local/share/Steam/steamapps/common/Half-Life/${MOD_NAME}


fetch-all-linux: fetch-runtime-gz fetch-runtime-gz fetch-zhlt-linux

fetch-runtime-gz:
	wget https://repo.steampowered.com/steamrt-images-scout/snapshots/latest-public-stable/com.valvesoftware.SteamRuntime.Sdk-i386-scout-sysroot.tar.gz

fetch-runtime-docker:
	wget https://repo.steampowered.com/steamrt-images-scout/snapshots/latest-public-stable/com.valvesoftware.SteamRuntime.Sdk-i386-scout-sysroot.Dockerfile

fetch-zhlt-linux:
	wget --content-disposition "https://twhl.info/wiki/embed/Vluzacn's_ZHLT_v34_Linux"
	unzip "Vluzacn's ZHLT v34 Linux.zip" "tools/*"
	chmod +x tools/*

fetch-zhlt-windows:
	wget --content-disposition "https://twhl.info/wiki/embed/Vluzacn's_ZHLT_v34"


build-steam-runtime:
	docker build \
	-f com.valvesoftware.SteamRuntime.Sdk-i386-scout-sysroot.Dockerfile \
	-t steamrt_scout_i386:latest \
	.


build: build-map build-mod

build-mod:
	docker run --rm \
	       -v $(PWD):$(PWD) \
	       -w $(PWD) \
	       steamrt_scout_i386:latest \
	       bash -c "cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=${BUILD_TYPE} -B build \
	             && cmake --build build -j$$(nproc)"
	cd build && mkdir -p ${MOD_DIR}/dlls    && cp dlls/hl.so ${MOD_DIR}/dlls \
	         && mkdir -p ${MOD_DIR}/cl_dlls && cp cl_dll/client.so ${MOD_DIR}/cl_dlls

build-map:
	export tools_dir="$(PWD)/tools" \
	    && mkdir -p ${MOD_DIR}/maps \
	    && cp -f ${MAP_FILE} ${MOD_DIR}/maps \
	    && cd ${MOD_DIR}/.. \
	    && $$tools_dir/hlcsg_x64 ${MOD_DIR}/maps/${MAP_FILE} -nowadtextures \
	    && $$tools_dir/hlbsp_x64 ${MOD_DIR}/maps/${MAP_FILE} -chart \
	    && $$tools_dir/hlvis_x64 ${MOD_DIR}/maps/${MAP_FILE} \
	    && $$tools_dir/hlrad_x64 ${MOD_DIR}/maps/${MAP_FILE} -chart

test:
	export lol="sasd" && \
	echo $$lol


run:
	steam -applaunch 70 -game ${MOD_NAME} -dev -condebug

help:
	@echo "Linux guide:"
	@echo ""
	@echo "    0. Configure (preferably rootless) Docker or Podman and install `wget`"
	@echo "    1. Edit `MOD_DIR` in the `Makefile` to use your \"Half-Life\" Steam folder."
	@echo "    2. Fetch Steam runtime, runtime docker and also map compile tools unziping them:"
	@echo ""
	@echo "           make fetch-all-linux"
	@echo ""
	@echo "    3. Build steam runtime:"
	@echo ""
	@echo "           make build-steam-runtime"
	@echo ""
	@echo "    4. Build mod and map:"
	@echo ""
	@echo "           make build"
	@echo ""
	@echo "    5. Run the game:"
	@echo ""
	@echo "           make run"
	@echo ""
	@echo "       Then inside Half-Life console ('\`' key) type `map ...`"
