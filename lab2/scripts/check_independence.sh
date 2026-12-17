#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
project_dir="$(cd "$script_dir/.." && pwd)"
cd "$project_dir"
if grep -RInE '#include[[:space:]]*[<"](cli\.h|cli/)|lab2_cli' include/audio_collection src/audio_collection; then
    echo "Домен audio_collection зависит от консольного интерфейса" >&2
    exit 1
fi
if grep -RInE 'std::(cin|cout|cerr|clog)|#[[:space:]]*include[[:space:]]*<iostream>' include/audio_collection src/audio_collection; then
    echo "В доменном коде используется глобальный консольный поток" >&2
    exit 1
fi
echo "Домен независим от консольного интерфейса"
