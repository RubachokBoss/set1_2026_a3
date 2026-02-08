# HyperLogLog Implementation
## Структура

Основные файлы:
- RandomStreamGen.h/cpp - генератор случайных потоков
- HashFuncGen.h/cpp - генератор хеш-функций  
- HyperLogLog.h/cpp - стандартная реализация
- HyperLogLogImproved.h/cpp - улучшенная версия
- main.cpp - основная программа
- main_improved.cpp - сравнение версий
- visualize.py - визуализация результатов

## Сборка

Требуется C++17 компилятор и CMake 3.10+.

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

Для визуализации нужен Python 3 с pandas, matplotlib и numpy:
```bash
pip install -r requirements.txt
```

## Запуск

```bash
cd build
./main              # основная программа
./main_improved      # сравнение версий
cd ..
python3 visualize.py # визуализация
```

## Параметры

Используется B=14, что дает 16384 регистра и теоретическую ошибку около 0.81%. Память стандартной версии - 16 KB, улучшенной - 10 KB за счет упакованного хранения регистров.

## Результаты

После запуска создаются CSV файлы с результатами и графики сравнения оценок с точными значениями, статистики с областью неопределенности.
