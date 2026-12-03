option(AOC_ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers" OFF)
option(AOC_ENABLE_LTO "Enable link-time optimization for Release builds" ON)

add_library(aoc_options INTERFACE)
target_compile_definitions(aoc_options INTERFACE
    AOC_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    # Enable libc++ precondition checks for Debug configurations, including in the IDE.
    "$<$<CONFIG:Debug>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG>"
)
target_compile_options(aoc_options INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
    target_compile_options(aoc_options INTERFACE "$<$<CONFIG:Release>:-mcpu=native>")
else()
    target_compile_options(aoc_options INTERFACE "$<$<CONFIG:Release>:-march=native>")
endif()

if(AOC_ENABLE_SANITIZERS)
    target_compile_options(aoc_options INTERFACE
        -fsanitize=address,undefined
        -fno-sanitize-recover=undefined
        -fno-omit-frame-pointer
    )
    target_link_options(aoc_options INTERFACE -fsanitize=address,undefined)
endif()
