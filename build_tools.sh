#!/bin/sh

echo "This script is deprecated. Next time, run \"make tools\" instead."
exec make -f make_tools.mk tools CXX="${1:-g++}"
