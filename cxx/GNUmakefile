# SoftRelTools GNUmakefile for DAQDataFormats C++ subdirectories

# Compile the files in the src, test, and unittest subdirectories

ifeq ($(ISITONLINE),1)
	SUBDIRS = src test unittest
else
	SUBDIRS = src
endif

################################
include SoftRelTools/standard.mk
