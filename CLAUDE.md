# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

NOvA DAQDataFormats is a C++ library defining binary data format specifications for the NOvA neutrino experiment's Data Acquisition (DAQ) system at Fermilab. It provides serialization/deserialization of all raw detector data structures.

## Build System

This project supports two build systems:

**CMake (modern)** — uses `cetbuildtools` (`cet_make_library`, `cet_make_exec`):
```bash
mkdir build && cd build
cmake ..
make
```

**SoftRelTools (legacy)** — uses GNUmakefile throughout:
```bash
make         # Build library
make UNITTESTS  # Build and run unit tests
```

Dependencies: `PackageVersion`, Boost (`system`, `regex`, `filesystem`, `thread`, `date_time`)

The shared library is named `DAQDataFormats`. Example executables `FEBSimulatorExample` and `DCMSimulatorExample` are built from `cxx/src/`.

## Running Tests

**Unit tests** (CppUnit framework, `cxx/unittest/`):
```bash
make UNITTESTS        # Via SoftRelTools
./ddfunittest         # Run directly after building
```
Requires `FHICL_FILE_PATH` pointing to `config/MessageFacility.cfg` for logging.

**Integration test programs** (`cxx/test/`):
```bash
make cxx/test/RawNanoSliceTest   # Build a specific test
./RawNanoSliceTest               # Run it
```

**Documentation** (LaTeX, in `doc/DataFormatsDoc/`):
```bash
make      # DVI output
make pdf  # PDF output
make ps   # PostScript output
```

## Architecture

### Data Hierarchy

Data is organized in a nested hierarchy matching the physical DAQ system:

```
RawRun
  └── RawEvent
        ├── RawDataBlock
        │     └── RawMicroSlice / RawMicroBlock
        │           └── RawNanoSlice  (individual detector hits)
        ├── RawTrigger
        ├── RawConfigurationBlock
        └── RawSummaryDCMData
```

All classes inherit from `RawDAQData` (base abstract class in `cxx/include/RawDAQData.h`).

### Key Design Patterns

**Versioning**: Each data structure has multiple versioned implementations (V0, V1, V2...) that form an inheritance chain ending in the unversioned "current" class. For example: `RawNanoSliceV0` → `RawNanoSliceV1` → ... → `RawNanoSliceV5` → `RawNanoSlice`. The base `RawDAQData::figureOutTheVersion()` dispatch reads binary version bits and sets function pointers accordingly via `setFunctionPointers()`.

**Function pointer dispatch**: Rather than virtual functions for hot paths, versioned behavior is implemented via function pointer delegates (see `FunctionBind.h`). Each version class defines its own `setFunctionPointers()` which binds member functions to the `_function_*` delegates declared in the first version class.

**Template include files**: `DataFormatFirst.inc` and `DataFormatLast.inc` are `#include`d at the start and end of versioned headers to `#define`/`#undef` context macros (`CURRENT_CLASS`, `CURRENT_CLASS_VERSION`, `PREVIOUS_VERSION_CLASS_NAME`, etc.) that the Macros.h system uses.

**Macro-based code generation**: `Macros.h` provides macros like `IMPLEMENT_GET_AND_SET_MAIN()`, `INIT_GET_AND_SET_FUNCTION()` that generate get/set accessor methods. Bit field access uses `BITFIELDGET`/`BITFIELDSET` macros from `BitFields.h` operating on named `WORD_*`, `MASK_*`, and `SHIFT_*` constants defined per field.

**Buffer management**: `_Buffer` points either to `_InternalBuffer` (a `std::vector<uint32_t>`) or an external memory region. `setBufferSource()` switches to external; `resetBufferSource()` switches back. All accessors use `RAWBUFF32` / `RAWBUFF16` macros to cast `_Buffer`. Deep copy vs. shallow copy semantics are explicit.

**Core I/O interface** (required in every concrete class):
- `readData(const void*)` — deserialize from buffer
- `writeData(const void*)` — serialize to buffer
- `sizeofdata()` — return packed size in 32-bit words
- `print()` — human-readable dump

### All code is in namespace `daqdataformats`

Headers use the include path prefix `DAQDataFormats/` (e.g., `#include "DAQDataFormats/RawNanoSlice.h"`).
