cmake_minimum_required(VERSION 3.10)
project(HyperLogLog CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа
add_executable(main
    main.cpp
    RandomStreamGen.cpp
    HashFuncGen.cpp
    HyperLogLog.cpp
)

# Программа для сравнения улучшенной версии
add_executable(main_improved
    main_improved.cpp
    RandomStreamGen.cpp
    HashFuncGen.cpp
    HyperLogLog.cpp
    HyperLogLogImproved.cpp
)

# Оптимизация для релиза
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

