#!/usr/bin/env bash
# Запуск course2_lab2 на данных из ip_filter.tsv.
#
#   ./run.sh            вывод в консоль
#   ./run.sh out.txt    сохранить вывод в файл
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

exe="build/linux-gcc/course2_lab2"
data="ip_filter.tsv"

if [[ ! -x $exe ]]; then
    echo "Нет бинарника: $exe" >&2
    echo "Собери его: cmake --build --preset linux-gcc" >&2
    exit 1
fi

if [[ ! -f $data ]]; then
    echo "Нет файла с данными: $PWD/$data" >&2
    exit 1
fi

if [[ $# -gt 0 ]]; then
    "$exe" < "$data" > "$1"
    echo "Результат записан в $1" >&2
else
    exec "$exe" < "$data"
fi
