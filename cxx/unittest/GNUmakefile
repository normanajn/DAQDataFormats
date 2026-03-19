# SoftRelTools GNUmakefile for DAQDataFormats C++ unittest directory 

# Build the unittest library
LIB = libDAQDataFormatsunittest

# Compile all the .cpp files in this directory into the library
LIBCPPFILES = $(wildcard *.cpp)

# Build the package unittest binaries
TBINS = $(basename $(wildcard *.cc))

# Use the "simple binary" rules to generate the unittest binaries
SIMPLEBINS = $(TBINS)

# Link the binaries with the current package library and the
# unittest library
BINLIBS += -lDAQDataFormatsunittest -lDAQDataFormats -lPackageVersion -lNovaDAQUtilities
BINLIBS += -lTrace

# Run each of the binaries in this directory as unit tests
UNITTESTS = $(TBINS)

#ifneq "$(findstring LinuxPPC, $(SRT_ARCH))" ""
  # only for PPC
#  override LDFLAGS := -static $(LDFLAGS)
#endif

################################
include SoftRelTools/standard.mk
include SoftRelTools/cppunit.mk
include SoftRelTools/arch_spec_boost.mk
include SoftRelTools/arch_spec_mf_shared.mk
