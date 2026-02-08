#!/bin/bash
# Скрипт для сборки проекта

# Получаем абсолютный путь к корню проекта
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

mkdir -p build
cd build
cmake "$PROJECT_ROOT"
cmake --build .

if [ $? -eq 0 ]; then
    echo ""
    echo "Сборка завершена!"
    echo "Запуск: cd build && ./main или cd build && ./main_improved"
    echo "Визуализация: python3 visualize.py"
else
    echo ""
    echo "Ошибка при сборке!"
    exit 1
fi

