# SoftRelTools GNUmakefile for DAQDataFormats C++ source directory 

PACKAGE = DAQDataFormats

CXXFLAGS += -Wall

# produce a shared library
LIB_TYPE    := both

# Build the package library
LIB = lib$(PACKAGE)

# Compile all the .cpp files in this directory into the library
LIBCPPFILES = $(wildcard *.cpp)

# Build the package binaries
BINS = $(basename $(wildcard *.cc))

# Use the "simple binary" rules to generate the binaries
SIMPLEBINS = $(BINS)

# Link the binaries with libDAQDataFormats (plus the libraries defined in the
# *.mk files).
BINLIBS += -l$(PACKAGE) -lPackageVersion

# Build Doxygen documentation (unless: make DOX=0)
ifeq ($(ISITONLINE),1)
	ifneq ($(DOX),0)
	  DOXYGEN_CONFIG_FILE = ../../config/doxygen_cxx.config
	  DOXYGEN_OUT_DIR = $(docdir)/$(PACKAGE)/cxx
	  DOXYGEN_PREREQ = $(LIBCPPFILES)
	endif
endif

################################
include SoftRelTools/standard.mk
include SoftRelTools/arch_spec_boost.mk
ifeq ($(ISITONLINE),1)
	include SoftRelTools/doxygen.mk
endif
