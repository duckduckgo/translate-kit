/*
 * Copyright 2026 DuckDuckGo
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// Binary-size stub for libc++abi's Itanium C++ demangler (~130 KB of .so).
//
// Nothing in translate-kit demangles names. The only caller is libc++abi's
// default terminate handler, which uses it to pretty-print an uncaught
// exception's type before aborting. Defining the symbol here means the linker
// never pulls the real demangler out of the static libc++abi; the terminate
// message then shows the mangled type name instead.
//
// Reports failure the way the real function does on allocation failure
// (status -2 would mean "invalid name"; -1 is "memory allocation failure"),
// which makes every caller fall back to the mangled name.

#include <cstddef>

extern "C" __attribute__((visibility("hidden")))
char* __cxa_demangle(const char* /*mangled_name*/, char* /*output_buffer*/,
                     std::size_t* /*length*/, int* status) {
    if (status != nullptr) *status = -1;
    return nullptr;
}
