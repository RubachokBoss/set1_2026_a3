#!/bin/bash
# Скрипт для полной очистки и пересборки проекта

# Получаем абсолютный путь к корню проекта
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "Очистка build директории и файлов CMake..."
cd "$PROJECT_ROOT"
rm -rf build
rm -f CMakeCache.txt Makefile cmake_install.cmake
rm -rf CMakeFiles
mkdir -p build

echo "Переход в build директорию..."
cd build

echo "Запуск CMake..."
cmake "$PROJECT_ROOT"

echo "Сборка проекта..."
cmake --build .

if [ $? -eq 0 ]; then
    echo ""
    echo "========================================="
    echo "Сборка завершена успешно!"
    echo "========================================="
    echo ""
    echo "Запуск основной программы:"
    echo "  cd build && ./main"
    echo ""
    echo "Запуск программы сравнения версий:"
    echo "  cd build && ./main_improved"
    echo ""
    echo "Визуализация результатов (из корня проекта):"
    echo "  python3 visualize.py"
    echo ""
else
    echo ""
    echo "========================================="
    echo "Ошибка при сборке!"
    echo "========================================="
    exit 1
fi

