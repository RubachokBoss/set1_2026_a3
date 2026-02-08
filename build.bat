@echo off
REM Скрипт для сборки проекта на Windows

if not exist build mkdir build
cd build
cmake ..
cmake --build .

echo.
echo Сборка завершена!
echo Запуск: main.exe или main_improved.exe
echo Визуализация: python ..\visualize.py

cd ..

