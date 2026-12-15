#!/bin/sh

exec make -f make_tools.mk tools CXX="${1:-g++}"
