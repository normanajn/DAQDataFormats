# SoftRelTools GNUmakefile for DAQDataFormats top level

ifneq (,$(findstring novadaq,$(SRT_DIST)))
	export ISITONLINE = 1
else
	export ISITONLINE = 0
endif

# Subdirectories
SUBDIRS = cxx

# Header files go in cxx/include subdirectory
PACKAGE_INCLUDE = cxx/include

################################
include SoftRelTools/standard.mk
