# Building Ultra-Ray

Step by step for a Windows build of this engine (branch `ultra-ray`). The result replaces the game's exes of a
S.T.A.L.K.E.R. Anomaly 1.5.3 / G.A.M.M.A. install. Player-facing install notes live in the release's README; this page
is about producing the exes.

## Requirements

- Windows 10 or 11
- **Visual Studio 2026**, or **Visual Studio 2022 with the v143 toolset** (the solution is `src/engine-vs2026.sln`)
- **Windows 10 SDK, 10.0.26 or newer** (its `fxc.exe` compiles the FSR 3.1 shaders)
- Git (the repository has one submodule)

## 1. Get the source

Clone the branch with its submodule:

```
git clone --branch ultra-ray --recurse-submodules <this repository's URL>
```

Already cloned? Restore the submodule (`src/3rd party/optick-git`):

```
git submodule update --init --recursive
```

## 2. Fetch what you need

The build itself needs no NuGet packages and no SDK downloads to link — **the DLSS and XeSS SDKs are optional**: when
`src/3rd party/NVIDIA-DLSS` or `src/3rd party/Intel-XeSS` is absent, the build simply compiles without DLSS / XeSS
support (the DX12 exe delay-loads the XeSS DLLs, so it starts without them too). The FSR 3.1 shader blobs, however, are
generated from the vendored sources and are required.

### The FSR shaders (required)

The D3D11 FSR upscaler passes are compiled into C headers by `compile_shaders.ps1` (it finds `fxc.exe` in the Windows
SDK):

```
powershell -ExecutionPolicy Bypass -File "src/3rd party/FidelityFX-FSR3/compile_shaders.ps1"
```

The DX12 exe (built by the DX11-AVX configuration, step 4) also needs the frame-generation blobs, compiled by
`compile_shaders_dx12.ps1` with AMD's shader compiler (`FidelityFX_SC.exe`, fetched here from the FidelityFX SDK v1.1.4
binary store — this is what the CI does):

```
git clone --depth 1 --branch v1.1.4 --filter=blob:none --sparse https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK.git ffx-sdk
git -C ffx-sdk sparse-checkout set --no-cone /sdk/tools/binary_store/
powershell -ExecutionPolicy Bypass -File "src/3rd party/FidelityFX-FSR3/compile_shaders_dx12.ps1" -Compiler "ffx-sdk/sdk/tools/binary_store/FidelityFX_SC.exe"
```

### The NVIDIA DLSS SDK (optional; releases ship v310.9.16)

```
git clone --depth 1 --branch v310.9.16 --filter=blob:none --sparse https://github.com/NVIDIA/DLSS.git "src/3rd party/NVIDIA-DLSS"
git -C "src/3rd party/NVIDIA-DLSS" sparse-checkout set --no-cone /include/ /LICENSE.txt /lib/Windows_x86_64/x64/nvsdk_ngx_d.lib
```

### The Intel XeSS SDK (optional; DX12 upscaling and frame generation; v3.0.2)

```
git clone --depth 1 --branch v3.0.2 --filter=blob:none --sparse https://github.com/intel/xess.git "src/3rd party/Intel-XeSS"
git -C "src/3rd party/Intel-XeSS" sparse-checkout set --no-cone /inc/ /lib/ /LICENSE.txt /bin/libxess.dll /bin/libxess_fg.dll /bin/libxell.dll
```

## 3. Open the solution

Open `src/engine-vs2026.sln`. Its configurations (all x64): `DX8`, `DX9`, `DX10`, `DX11`, `DX8-AVX`, `DX9-AVX`,
`DX10-AVX`, `DX11-AVX` (plus `ProfiledDX11`, `Release`, `Release-AVX` and the `Verified*` ones, used for testing).

## 4. Pick the configurations and build

For the game's exes, build these two:

- **`DX11-AVX`** — the one to build: produces `AnomalyDX11AVX.exe` (the DX11 renderer) **and** `AnomalyDX12AVX.exe`
  (the DX12 renderer — the `xrEngineDX12` / `xrRender_R5` projects are built in the DX11-AVX configuration only).
- **`DX11`** — produces `AnomalyDX11.exe`, for CPUs without AVX.

Build them in the IDE, or from a developer prompt from the repository root:

```
msbuild /m /p:Configuration=DX11-AVX src/engine-vs2026.sln
msbuild /m /p:Configuration=DX11 src/engine-vs2026.sln
```

The other six configurations build the older renderers' exes (`DX10`, `DX9`, `DX8` and their AVX variants) the same way.

## 5. Where the exes land

In `_build\_game\bin_dbg\` next to the repository root (`AnomalyDX11AVX.exe`, `AnomalyDX12AVX.exe`, `AnomalyDX11.exe`,
and their `.pdb` files) — the output folder every configuration writes to.

## 6. Run your build

Over a working Anomaly 1.5.3 / GAMMA install (the engine's gamedata in place, e.g. a Modded Exes or neXt-Ray install):

1. Copy the exes into `Anomaly\bin\`.
2. For the features you built in, copy the runtime DLLs next to the exes: `nvngx_dlss.dll` (from the fetched DLSS SDK,
   `lib/Windows_x86_64/rel/nvngx_dlss.dll`) and, for XeSS on the DX12 exe, `libxess.dll`, `libxess_fg.dll`,
   `libxell.dll` (the XeSS SDK's `bin`).
3. The engine's gamedata (the repository's `gamedata` folder — the options menu, the gamepad scripts, the patched
   shaders) goes into the game like a release's `db\mods\00_modded_exes_gamedata.db0` (the CI packs it with
   `compressor/! compress_gamedata.cmd`), or as a loose `gamedata` folder — loose files win over the db0.
4. **On the first launch of your build, delete the game's `appdata\shaders_cache` folder** so no compiled shader from a
   previous engine build lingers, then let the game recompile everything (the progress shows at the bottom of the
   screen; afterwards the cache is keyed by the shader sources' fingerprint, so changed shader mods recompile on their
   own).

## 7. The CI alternative

[`.github/workflows/msbuild.yml`](../.github/workflows/msbuild.yml) builds it on GitHub Actions — no local toolchain
needed. On every push and pull request to `ultra-ray`, `main` and `master` it:

1. packs the engine's `gamedata` into `00_modded_exes_gamedata.db0` with the compressor;
2. builds **all eight configurations** (`DX11`, `DX10`, `DX9`, `DX8` and their `-AVX` variants) of the branch — and, in a
   second job, the same eight of the upstream `all-in-one-vs2022-wpo-mt` branch (the stock Modded Exes MT-TEST exes);
3. before each build it fetches the **NVIDIA DLSS SDK** (a sparse clone of `NVIDIA/DLSS` into `src/3rd party/NVIDIA-DLSS`)
   and compiles the **FSR 3.1 shaders** (`compile_shaders.ps1`);
4. uploads the exes and the PDB zips as artifacts of the run, and a release job packs them with the gamedata db0, the MT
   PDBs and `nvngx_dlss.dll` into the date-named `STALKER-Anomaly-modded-exes_*.zip` / `-MT-TEST_*.zip` zips.

So: push the branch (or open a pull request) and take the exes from the workflow run's artifacts. The XeSS SDK is
fetched the same sparse-clone way by the release and dev-build workflows; a local build fetches what it needs (step 2).
