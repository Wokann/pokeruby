#!/bin/sh
set -e

echo "Checking Ruby 1.0"
make tidy >/dev/null
make compare_ruby

echo "Checking Ruby 1.1"
make tidy >/dev/null
make compare_ruby_rev1

echo "Checking Ruby 1.2"
make tidy >/dev/null
make compare_ruby_rev2

echo "Checking Sapphire 1.0"
make tidy >/dev/null
make compare_sapphire

echo "Checking Sapphire 1.1"
make tidy >/dev/null
make compare_sapphire_rev1

echo "Checking Sapphire 1.2"
make tidy >/dev/null
make compare_sapphire_rev2
