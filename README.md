<div align="center">
  <a href="https://quanux.org/HiveDB"><img src="assets/hivedb-hero-terminal.svg" width="100%" alt="QuanuX HiveDB · Parallel copies · Dispatch mirrored copies concurrently."></a>
  <img src="assets/hivedb-pillars-matrix.svg" width="100%" alt="Target · One copy · Serial dispatch → Mirror · Two copies · Concurrent dispatch → Receipt · Compare both · Wait for matching evidence">
  <img src="assets/hivedb-formal-specs.svg" width="100%" alt="HiveDBParallel · HiveDB::parallel · CMake 3.31+   /   POSIX">
</div>

<div align="center">

# QuanuX HiveDB · Parallel copies

**When can two copies proceed together?**

[Worked example](#worked-example) · [Install](#rolling-install) · [Build from source](#build-from-source) · [HiveDB core](https://github.com/QuanuX/HiveDB) · [Downloads](https://quanux.org/HiveDB#install)

</div>

Separate devices can work concurrently on the same publication. This policy gives the writer host a dispatch choice. The host retains ownership of the journal, storage and acknowledgment boundary.

## Worked example

Supply one destination and a valid batch to select `HIVEDB_SERIAL_COPIES`. Add a second destination and the selection becomes `HIVEDB_PARALLEL_COPIES`. If one copy finishes first, keep the intent pending until the writer confirms both receipts. Reconcile an uncertain outcome against the original request.

[Copy dispatcher](plugins/modules/parallel.c) · `HIVEDB_DISPATCH_V1` · D02

The policy accepts 1–32,768 rows with one or two copies. It creates no drives, replicas or worker threads itself. Measure the complete publication on the intended storage layout. Synchronization and journal work can dominate the dispatch saving.

## Rolling install

This selection builds **HiveDBParallel 0.2.0** in the HiveDB rolling distribution. The RC4 bundle pairs the 0.2.0 extensions with the 0.1.0 native SDK. On Linux or macOS, provide CMake 3.31+, a C++26 toolchain and the [prerequisites below](#build-from-source).

```sh
conda create -n hivedb --override-channels -c QuanuX/label/rolling hivedb
conda activate hivedb
hive-plugins install --plugin parallel
```

This installs the module. The writer host must load the file explicitly. To install the host separately, use `hive-plugins install --plugin writer_runtime`. Use the paths printed by the installer if your prefix or release changes. To select this frozen beta in a fresh environment, use `-c QuanuX/label/beta hivedb=0.2.0rc4` in place of the rolling channel and package above.

## Build from source

This component requires HiveDBPluginApi 0.2.0 EXACT CONFIG. Use `prerequisites` for the installed prefixes separated by semicolons and `prefix` for a new installation directory.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prerequisites"
cmake --build build --parallel
cmake --install build
```

Import the module target in a consuming project and resolve its installed file for your host. The example sets a path for an existing executable target named `review`.

```cmake
find_package(HiveDBParallel 0.2.0 EXACT CONFIG REQUIRED)
target_compile_definitions(review PRIVATE
  "HIVE_MODULE_PATH=\"$<TARGET_FILE:HiveDB::parallel>\"")
```

Keep this prefix separate from earlier combined HiveDBPlugins installations. Use a consistent core mode and compatible toolchain across linked packages.

## Ownership and license

**Copyright © 2026 QuanuX.** QuanuX develops and maintains HiveDB and does not accept outside contributions.

QuanuX licenses this component under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`). See [NOTICE](NOTICE) for attribution.
