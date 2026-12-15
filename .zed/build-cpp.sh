#!/usr/bin/env bash
set -euo pipefail

mode=$1
build_dir="$ZED_WORKTREE_ROOT/build"
cache_dir="$build_dir/$mode/$ZED_RELATIVE_FILE"

mkdir -p -- "$build_dir"
(
    flock -s 9
    mkdir -p -- "$cache_dir"
    flock "$cache_dir/.lock" make -rs -C "$cache_dir" \
        -f "$ZED_WORKTREE_ROOT/.zed/cpp.mk" MODE="$mode"
) 9<"$build_dir"

if [[ "$mode" == run ]]; then
    exec "$cache_dir/program"
fi
