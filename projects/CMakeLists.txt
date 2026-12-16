# DOES NOT BUILD! Used for code inspection.

cmake_minimum_required(VERSION 3.6)
set(CMAKE_C_STANDARD 90)
project(pokeruby.gba)

add_definitions(-DENGLISH -DREVISION=0 -DRUBY -DDEBUG=0 -DDEBUG_FIX=0 -DMODERN=0)

file(GLOB_RECURSE C_SOURCES ../src/*.c ../src/*.h ../include/*.h)
file(GLOB_RECURSE ASM_SOURCES ../src/*.s ../asm/*.s ../asm/*.inc ../constants/*.inc ../data/*.s ../data/*.inc ../include/*.inc ../sound/*.inc ../sound/MPlayDef.s ../libagbsyscall/*.s)
include_directories(../include ../tools/agbcc/include ../tools/agbcc)

add_executable(pokeruby.gba ${C_SOURCES} ${ASM_SOURCES})
