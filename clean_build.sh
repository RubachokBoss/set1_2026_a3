#!/bin/bash
# Скрипт для очистки и пересборки проекта

echo "Очистка build директории..."
rm -rf build
mkdir build

echo "Сборка проекта..."
cd build
cmake ..
cmake --build .

echo ""
echo "Сборка завершена!"
echo "Запуск: ./main или ./main_improved"

