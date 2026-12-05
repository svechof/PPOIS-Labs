#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
project_dir="$(cd "$script_dir/.." && pwd)"
cd "$project_dir"
source_dirs=(include src cli tests)
if grep -RInE 'TODO|FIXME|XXX|HACK|^[[:space:]]*#[[:space:]]*if[[:space:]]+0|using[[:space:]]+namespace[[:space:]]+std' "${source_dirs[@]}"; then
    echo "Запрещённый маркер или конструкция найдена" >&2
    exit 1
fi
if grep -RInE '\b(temp|tmp|buffer|help|k1|k2|bcv|draft3)\b' include src cli; then
    echo "Найдено запрещённое или недостаточно осмысленное имя" >&2
    exit 1
fi
if find "${source_dirs[@]}" -type f \( -name '*.h' -o -name '*.cpp' \) -print0 |
   xargs -0 perl -CSD -Mutf8 -ne 'chomp; if (length($_) > 150) { print "$ARGV:$.: строка длиннее 150 символов\n"; $failed = 1 } close ARGV if eof; END { exit($failed ? 1 : 0) }'; then
    :
else
    exit 1
fi

echo "Проверка стиля завершена успешно"
