#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
config="Debug"
build_dir=""
target=""
jobs=""
generator=""
windows=false
clean_first=false

usage() {
    cat <<'EOF'
Usage: ./build.sh [options]

Configure and build VEngine with CMake. Native builds are the default.

Options:
  -B, --build-dir DIR  Build directory (default: build/native or build/windows)
  -t, --target NAME    Build one CMake target (for example Box3dGame)
  -c, --config NAME    Build configuration (default: Debug)
  -j, --jobs N         Run N build jobs in parallel
  -G, --generator NAME Select a CMake generator
      --windows        Cross-compile for Windows with MinGW-w64
      --clean-first    Clean the selected targets before building
  -h, --help           Show this help
EOF
}

while (($# > 0)); do
    case "$1" in
        -B|--build-dir) (($# >= 2)) || { echo "Error: $1 requires a directory." >&2; exit 2; }; build_dir="$2"; shift ;;
        -t|--target) (($# >= 2)) || { echo "Error: $1 requires a target name." >&2; exit 2; }; target="$2"; shift ;;
        -c|--config) (($# >= 2)) || { echo "Error: $1 requires a configuration." >&2; exit 2; }; config="$2"; shift ;;
        -j|--jobs) (($# >= 2)) && [[ "$2" =~ ^[1-9][0-9]*$ ]] || { echo "Error: $1 requires a positive integer." >&2; exit 2; }; jobs="$2"; shift ;;
        -G|--generator) (($# >= 2)) || { echo "Error: $1 requires a generator name." >&2; exit 2; }; generator="$2"; shift ;;
        --windows) windows=true ;;
        --clean-first) clean_first=true ;;
        -h|--help) usage; exit 0 ;;
        *) echo "Error: unknown option: $1" >&2; usage >&2; exit 2 ;;
    esac
    shift
done

command -v cmake >/dev/null 2>&1 || { echo "Error: cmake is not installed or not on PATH." >&2; exit 1; }

if [[ -z "$build_dir" ]]; then
    if [[ "$windows" == true ]]; then
        build_dir="$script_dir/build/windows"
    else
        build_dir="$script_dir/build/native"
    fi
fi

configure_args=(-S "$script_dir" -B "$build_dir" -DCMAKE_BUILD_TYPE="$config")
if [[ -n "$generator" ]]; then
    configure_args+=(-G "$generator")
fi
if [[ "$windows" == true ]]; then
    for command_name in x86_64-w64-mingw32-gcc x86_64-w64-mingw32-g++ x86_64-w64-mingw32-windres; do
        command -v "$command_name" >/dev/null 2>&1 || { echo "Error: Windows cross-compiler command not found: $command_name" >&2; exit 1; }
    done
    configure_args+=("-DCMAKE_TOOLCHAIN_FILE=$script_dir/cmake/toolchains/mingw-w64-x86_64.cmake")
fi

cmake "${configure_args[@]}"

build_args=(--build "$build_dir" --config "$config")
[[ -z "$target" ]] || build_args+=(--target "$target")
[[ -z "$jobs" ]] || build_args+=(--parallel "$jobs")
[[ "$clean_first" == false ]] || build_args+=(--clean-first)
cmake "${build_args[@]}"
