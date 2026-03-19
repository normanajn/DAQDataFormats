# SoftRelTools GNUmakefile for DAQDataFormats C++ source directory 

# produce a shared library
LIB_TYPE    := shared

# Build the package library
#LIB = libDAQDataFormatstest
ROOTCINT    :=

# Compile all the .cpp files in this directory into the library
LIBCPPFILES = $(wildcard *.cpp)

# Build the package binaries
BINS = $(basename $(wildcard *.cc))

# Use the "simple binary" rules to generate the binaries
SIMPLEBINS = $(BINS)

# Link the binaries with libDAQDataFormats (plus the libraries defined in the
# *.mk files).
BINLIBS += -lDAQDataFormats -lPackageVersion \
	$(ROOTLIBS)


################################
include SoftRelTools/standard.mk
include SoftRelTools/arch_spec_boost.mk
#include SoftRelTools/doxygen.mk
#include SoftRelTools/arch_spec_root.mk
