# Attempt to load a config.make file.
# If none is found, project defaults in config.project.make will be used.
ifneq ($(wildcard config.make),)
	include config.make
endif

# make sure the the OF_ROOT location is defined
ifndef OF_ROOT
	OF_ROOT = /home/deansabbah/of_v0.12.2-RC1_linux_64_gcc10_release
#	OF_ROOT=/opt/openFrameworks
endif

# call the project makefile!
include $(OF_ROOT)/libs/openFrameworksCompiled/project/makefileCommon/compile.project.mk

.PHONY: copyprojectdata

copyprojectdata:
	mkdir -p bin/data
	cp -rf data/. bin/data/

# Copy project data for every normal build path
all: copyprojectdata
Debug: copyprojectdata
Release: copyprojectdata
DebugABI: copyprojectdata
ReleaseABI: copyprojectdata