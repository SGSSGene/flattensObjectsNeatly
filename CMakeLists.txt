# SPDX-FileCopyrightText: 2024 Simon Gene Gottlieb
# SPDX-License-Identifier: CC0-1.0
cmake_minimum_required (VERSION 3.31)

project(fon LANGUAGES CXX
            DESCRIPTION "fon -- flattens objects neatly")

if (PROJECT_IS_TOP_LEVEL)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        string(APPEND CMAKE_CXX_FLAGS " /EHsc") # also applies to dependencies, keeps user flags
    endif()
endif()

include(cmake/CPM.cmake)
CPMAddPackage("gh:SGSSGene/cpmpack@1.1.2")
loadCPMPack("${CMAKE_CURRENT_SOURCE_DIR}/cpmpack.json")
enable_testing()

if (PROJECT_IS_TOP_LEVEL)
    # BUILD_INTERFACE: only for this project's own targets (tests, examples), not exported on install
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(fon INTERFACE "$<BUILD_INTERFACE:/bigobj;/EHsc;-DNOMINMAX>")
    elseif (CMAKE_CXX_COMPILER_ID STREQUAL "IntelLLVM")
        target_compile_options(fon INTERFACE "$<BUILD_INTERFACE:-Wall;-Werror;-Wpedantic;-Wextra;-fPIC;-fp-model=strict>")
    else()
        target_compile_options(fon INTERFACE "$<BUILD_INTERFACE:-Wall;-Werror;-Wpedantic;-Wextra;-fPIC>")
    endif()
endif()
