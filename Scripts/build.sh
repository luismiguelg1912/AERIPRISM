#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$project_dir/Code/build"

cmake -DCMAKE_BUILD_TYPE=Release "$@" -S "$project_dir/Code" -B "$build_dir"
cmake --build "$build_dir" --parallel
