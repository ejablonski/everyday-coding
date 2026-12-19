cmake_minimum_required(VERSION 3.28)
project("everyday_coding" VERSION 1.3.20 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MESSAGE_CONTEXT_SHOW true)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()
include(CheckCXXSourceCompiles)
include(FetchContent)

set(FETCHCONTENT_QUIET FALSE)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    SYSTEM
)
FetchContent_MakeAvailable(catch2)

set(FASTFLOAT_INSTALL OFF CACHE BOOL "" FORCE)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
FetchContent_Declare(
    fast_float
    GIT_REPOSITORY https://github.com/fastfloat/fast_float.git
    GIT_TAG v6.1.6
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    SYSTEM
)
FetchContent_MakeAvailable(fast_float)
unset(CMAKE_POLICY_VERSION_MINIMUM)

set(SCN_USE_EXTERNAL_FAST_FLOAT ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    scn
    GIT_REPOSITORY https://github.com/eliaskosunen/scnlib.git
    GIT_TAG v4.0.1
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    SYSTEM
)
FetchContent_MakeAvailable(scn)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

check_cxx_source_compiles(
    "
    #include <ranges>
    #include <vector>
    int main() {
        std::vector<int> v{1, 2, 3};
        auto r = v | std::views::adjacent_transform<2>([](int a, int b) { return b - a; });
        return *r.begin();
    }
"
    HAVE_STD_ADJACENT_TRANSFORM
)

if(NOT HAVE_STD_ADJACENT_TRANSFORM)
    message(
        STATUS
        "std::views::adjacent_transform not available — fetching range-v3 fallback"
    )
    set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
    FetchContent_Declare(
        range-v3
        GIT_REPOSITORY https://github.com/ericniebler/range-v3.git
        GIT_TAG 0.12.0
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SYSTEM
    )
    FetchContent_MakeAvailable(range-v3)
    unset(CMAKE_POLICY_VERSION_MINIMUM)
endif()

find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
if(CLANG_TIDY_EXE)
    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
    set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
else()
    message(WARNING "clang-tidy not found! Disabling clang-tidy integration.")
endif()

# --- Compiler warnings, hardening & sanitizers (Linux Clang + Termux Clang) ---
# Based on OpenSSF Compiler Options Hardening Guide, scoped to project targets
# via an INTERFACE library so FetchContent dependencies are unaffected.
option(WARNINGS_AS_ERRORS "Treat compiler warnings as errors (-Werror)" ON)

if(ANDROID)
    # Termux/Android does not support ASan reliably out of the box
    set(_DEFAULT_SANITIZERS OFF)
else()
    set(_DEFAULT_SANITIZERS ON)
endif()
option(
    ENABLE_SANITIZERS
    "Enable AddressSanitizer and UndefinedBehaviorSanitizer"
    ${_DEFAULT_SANITIZERS}
)

# Support custom "Development" build type (-O2 -g) alongside standard "Debug"
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    set(
        CMAKE_CXX_FLAGS_DEVELOPMENT
        "-O2 -g"
        CACHE STRING
        "Flags used by the C++ compiler during Development builds."
    )
endif()

add_library(everyday_coding_hardening INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(
        everyday_coding_hardening
        INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wimplicit-fallthrough
            -ftrivial-auto-var-init=pattern
            -fstack-protector-strong
            $<$<CXX_COMPILER_ID:Clang>:-Wtautological-undefined-compare>
            $<$<BOOL:${WARNINGS_AS_ERRORS}>:-Werror>
    )

    # Enable STL bounds checks on both libstdc++ (Linux) and libc++ (Termux/Clang)
    target_compile_definitions(
        everyday_coding_hardening
        INTERFACE
            _GLIBCXX_ASSERTIONS
            _LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE
    )

    if(ENABLE_SANITIZERS)
        target_compile_options(
            everyday_coding_hardening
            INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer
        )
        target_link_options(
            everyday_coding_hardening
            INTERFACE -fsanitize=address,undefined
        )
    endif()
endif()

add_subdirectory(./AdventOfCode)
add_subdirectory(./LeetCode)
add_subdirectory(./ProjectEuler)
