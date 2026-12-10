#!/usr/bin/env bash
# Combine overlapping patches against the pinned HEAD without changing the real index.
set -eu

source_dir=$1
shift
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
(
    export GIT_INDEX_FILE="$work/index"
    git -C "$source_dir" read-tree HEAD
    for patch in "$@"; do
        git -C "$source_dir" apply --cached "$patch"
    done
    git -C "$source_dir" diff --cached --binary HEAD > "$work/stack.patch"
)

if ! git -C "$source_dir" apply --reverse --check "$work/stack.patch" 2>/dev/null; then
    git -C "$source_dir" apply "$work/stack.patch"
fi
