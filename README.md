# NOvA DAQDataFormats

C++ library defining the binary data format specifications for the [NOvA neutrino experiment](https://novaexperiment.fnal.gov/) Data Acquisition (DAQ) system at Fermilab. Provides serialization, deserialization, and inspection of all raw detector data structures.

Current version: **4.0**

## Overview

The library defines a hierarchical set of data structures that mirror the physical DAQ readout chain:

```
RawRun
  └── RawEvent
        ├── RawDataBlock
        │     └── RawMicroSlice / RawMicroBlock
        │           └── RawNanoSlice   ← individual detector hits
        ├── RawTrigger
        ├── RawConfigurationBlock
        └── RawSummaryDCMData
```

All classes live in the `daqdataformats` namespace and inherit from the abstract base `RawDAQData`. Each structure supports multiple binary format versions (V0, V1, V2…) with automatic version detection and backward compatibility.

## Building

### Prerequisites

| Dependency | Required | Notes |
|---|---|---|
| CMake ≥ 3.14 | Yes | |
| Boost | Yes | `system`, `regex`, `filesystem`, `thread`, `date_time` |
| PackageVersion | No | NOvA/Fermilab utility; a bundled fallback is used when absent |
| CppUnit | No | Required only for `BUILD_UNITTESTS` |
| messagefacility | No | Required only for `BUILD_UNITTESTS` (Fermilab art suite) |
| NovaDAQUtilities | No | Required only for `BUILD_UNITTESTS` |

### CMake build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

This produces the `DAQDataFormats` shared library. Example programs (`FEBSimulatorExample`, `DCMSimulatorExample`) and integration test programs are also built by default.

#### CMake options

| Option | Default | Description |
|---|---|---|
| `BUILD_EXAMPLES`  | `ON`  | FEBSimulator / DCMSimulator example programs |
| `BUILD_TESTS`     | `ON`  | Integration test programs in `cxx/test/` |
| `BUILD_UNITTESTS` | `ON`  | CppUnit unit tests in `cxx/unittest/` (auto-disabled if dependencies are missing) |

```bash
# Library only, no tests or examples
cmake -DBUILD_TESTS=OFF -DBUILD_UNITTESTS=OFF -DBUILD_EXAMPLES=OFF ..

# Custom install prefix
cmake -DCMAKE_INSTALL_PREFIX=/usr/local ..
make install
```

### SoftRelTools (legacy, online DAQ environment)

```bash
make
```

## Running Tests

**Unit tests** (CppUnit, in `cxx/unittest/`):
```bash
# Via CMake
cd build
ctest -V

# Directly
./cxx/unittest/ddfunittest
```
The unit test runner requires `FHICL_FILE_PATH` to include the directory containing `config/MessageFacility.cfg`.

**Integration test programs** (in `cxx/test/`):
```bash
cd build
./cxx/test/RawNanoSliceTest
```

Individual programs exist for each major data structure (e.g., `RawEventTest`, `RawTriggerTest`, `RawMicroSliceTest`). `DAQDataFormatDump` inspects binary data files.

## Usage

Include headers with the `DAQDataFormats/` prefix:

```cpp
#include "DAQDataFormats/RawNanoSlice.h"
#include "DAQDataFormats/RawMicroSlice.h"

using namespace daqdataformats;

// Construct a NanoSlice at a specific version
RawNanoSlice nano(/* version= */ 4);

// Populate from a NanoSlice parameter struct
NanoSlice params;
params.Header.FEBLinkID  = 2;
params.Header.PixelAddress = 22;
params.TimeStamp         = 1001;
params.PulseHeight       = 89;
RawNanoSlice nano2(params);
nano2.print();

// Shallow-copy onto an external buffer (zero-copy reads from DAQ stream)
RawNanoSlice nano3(buffer_ptr);

// Build a MicroSlice from FEB data
RawMicroSlice micro;
micro.addNanoSlice(nano2.getBuffer());

// Serialize to memory
micro.writeData(output_buffer);
// Deserialize from memory (version auto-detected)
micro.readData(input_buffer);
```

### Simulators

`FEBSimulator` and `DCMSimulator` generate synthetic detector data for testing:

```cpp
#include "DAQDataFormats/FEBSimulator.h"

FEBSimulator feb(/* link_number= */ 0, /* hit_probability= */ 0.1);
feb.generateNanoSlice(pixel_number, /* force= */ true);
if (feb.nonEmptyNanoSlice())
    feb.getLastNanoSlice()->print();
```

See `cxx/src/FEBSimulatorExample.cc` and `cxx/src/DCMSimulatorExample.cc` for full examples.

## Documentation

Full data format specification in LaTeX source under `doc/DataFormatsDoc/`:

```bash
cd doc/DataFormatsDoc
make         # DVI
make pdf     # PDF (via pdflatex)
make ps      # PostScript
make finalps # PostScript with embedded fonts
make finalpdf # PDF from PostScript
make clean   # Remove auxiliary files
make proper  # Remove all build output
```

Doxygen API documentation can be generated using `config/doxygen_cxx.config`.

## Repository Layout

```
cxx/
  include/   # 100+ header files — one per data structure and version
  src/       # Implementation files + example programs
  test/      # Integration test programs
  unittest/  # CppUnit unit tests
doc/
  DataFormatsDoc/   # LaTeX format specification
config/
  doxygen_cxx.config
  MessageFacility.cfg
```
