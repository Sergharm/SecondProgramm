#!/bin/sh
set -eu

source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
LAB4_RACE_LIBRARY=${LAB4_RACE_LIBRARY:-"$source_dir/../build/liblab4_race.so"}
export LAB4_RACE_LIBRARY

if [ ! -f "$LAB4_RACE_LIBRARY" ]; then
    echo "Сначала соберите лабораторную через CMake." >&2
    exit 1
fi

# Resolve the library before changing the working directory.
library_dir=$(CDPATH= cd -- "$(dirname -- "$LAB4_RACE_LIBRARY")" && pwd)
LAB4_RACE_LIBRARY="$library_dir/$(basename -- "$LAB4_RACE_LIBRARY")"

work_dir=$(mktemp -d)
trap 'rm -rf -- "$work_dir"' EXIT
cp "$source_dir/Lab4.Benchmarks.csproj" "$source_dir/Program.cs" "$work_dir/"
cd "$work_dir"
dotnet run -c Release -- "$@"
