#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="$project_dir/Code/build"
executable="$build_dir/aeriprism_main"

if [[ ! -x "$executable" ]]; then
    printf 'Ejecutable no encontrado. Compila primero con %s\n' "$project_dir/Scripts/build.sh" >&2
    exit 1
fi

# Use locally provisioned runtime libraries when they are present.
if [[ -d "$build_dir/runtime/lib" ]]; then
    export LD_LIBRARY_PATH="$build_dir/runtime/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi

exec "$executable" "$@"
