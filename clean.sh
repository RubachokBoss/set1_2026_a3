#!/bin/bash
# Скрипт для полной очистки всех файлов сборки

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "Очистка всех файлов сборки..."
cd "$PROJECT_ROOT"

# Удаление build директории
rm -rf build

# Удаление файлов CMake из корня проекта
rm -f CMakeCache.txt Makefile cmake_install.cmake
rm -rf CMakeFiles

# Удаление скомпилированных файлов
find . -name "*.o" -type f -delete
find . -name "*.exe" -type f -delete
find . -name "hll_experiment" -type f -delete
find . -name "test_hash" -type f -delete
find . -name "main" -type f -delete
find . -name "main_improved" -type f -delete

echo "Очистка завершена!"

