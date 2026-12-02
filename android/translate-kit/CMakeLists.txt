# Copyright 2026 Marcos Holgado
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Android JNI library. Pulls in the platform-agnostic core (../../core) and
# wraps it with a JNI shim, producing libtranslate-kit.so. Mirrors the DDG
# monorepo's httpsupgrade-impl/CMakeLists.txt (reproducible-build + 16 KB page
# link options).

cmake_minimum_required(VERSION 3.22.1)

project(translate_kit_jni LANGUAGES CXX)

# Build the shared core (static lib) from the repo root. An explicit binary dir
# is required because the source lives outside this directory tree.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../core ${CMAKE_CURRENT_BINARY_DIR}/translatekit_core)

add_library(translate-kit SHARED
        src/main/cpp/translate.cpp
        src/main/cpp/demangle_stub.cpp)

target_link_libraries(translate-kit
        PRIVATE
        translatekit_core
        log)

# Normalise source/build paths in debug metadata so native outputs are
# reproducible across different checkout locations.
target_compile_options(translate-kit
        PRIVATE
        "-fdebug-prefix-map=${CMAKE_SOURCE_DIR}=."
        "-fdebug-prefix-map=${CMAKE_BINARY_DIR}=."
        "-fvisibility=hidden")

# Export only the JNI entry points (JNIEXPORT), so the linker can drop engine,
# CLD2 and static libc++ code the JNI shim never reaches.
target_link_options(translate-kit
        PRIVATE
        "-Wl,--exclude-libs,ALL"
        "-Wl,--gc-sections"
        "-Wl,--icf=all"
        # Compact relocations and let lld tail-merge strings (~0.4 MB together).
        # RELR packs the relative relocations; the rest use Android's APS2
        # format. Bionic reads RELR from API 28 only via the DT_ANDROID_RELR
        # tags (standard DT_RELR needs API 30), hence --use-android-relr-tags
        # while minSdk is 28.
        "-Wl,--pack-dyn-relocs=android+relr"
        "-Wl,--use-android-relr-tags"
        "-Wl,-O2"
        "-Wl,--build-id=none"
        "-Wl,-z,common-page-size=16384"
        "-Wl,-z,max-page-size=16384")
