#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <cmath>
#include "RandomStreamGen.h"
#include "HashFuncGen.h"
#include "HyperLogLog.h"

void writeResultsToCSV(const EstimationStats& stats, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }
    
    file << "Step,StreamSize,ExactCount,Estimate,Error,RelativeError\n";
    
    for (size_t i = 0; i < stats.estimates.size(); ++i) {
        size_t exact = (i < stats.exactCounts.size()) ? stats.exactCounts[i] : 0;
        size_t size = (i < stats.streamSizes.size()) ? stats.streamSizes[i] : 0;
        double error = std::abs(static_cast<double>(exact) - stats.estimates[i]);
        double relError = (exact > 0) ? error / exact : 0.0;
        
        file << i << "," << size << "," << exact << "," 
             << std::fixed << std::setprecision(2) << stats.estimates[i] << ","
             << error << "," << relError << "\n";
    }
    
    file.close();
}

void writeMultiStreamStats(const std::vector<EstimationStats>& allStats, 
                          const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }
    
    file << "Step,MeanEstimate,StdDev,MeanExact\n";
    
    // Находим максимальное количество шагов
    size_t maxSteps = 0;
    for (const auto& stats : allStats) {
        if (stats.estimates.size() > maxSteps) {
            maxSteps = stats.estimates.size();
        }
    }
    
    // Вычисляем статистику для каждого шага
    for (size_t step = 0; step < maxSteps; ++step) {
        std::vector<double> estimates;
        std::vector<size_t> exacts;
        
        for (const auto& stats : allStats) {
            if (step < stats.estimates.size()) {
                estimates.push_back(stats.estimates[step]);
                if (step < stats.exactCounts.size()) {
                    exacts.push_back(stats.exactCounts[step]);
                }
            }
        }
        
        if (estimates.empty()) continue;
        
        // Вычисляем среднее и стандартное отклонение
        double meanEst = 0.0;
        for (double est : estimates) {
            meanEst += est;
        }
        meanEst /= estimates.size();
        
        double variance = 0.0;
        for (double est : estimates) {
            double diff = est - meanEst;
            variance += diff * diff;
        }
        variance /= (estimates.size() > 1) ? (estimates.size() - 1) : 1;
        double stdDev = std::sqrt(variance);
        
        double meanExact = 0.0;
        for (size_t ex : exacts) {
            meanExact += ex;
        }
        if (!exacts.empty()) {
            meanExact /= exacts.size();
        }
        
        file << step << "," << std::fixed << std::setprecision(2) 
             << meanEst << "," << stdDev << "," << meanExact << "\n";
    }
    
    file.close();
}

int main() {
    std::cout << "=== HyperLogLog Algorithm Implementation ===\n\n";
    
    // Stage 1: Тестирование инфраструктуры
    std::cout << "Stage 1: Тестирование инфраструктуры...\n";
    
    // Тест RandomStreamGen
    RandomStreamGen streamGen(42);
    std::vector<std::string> testStream = streamGen.generateStream(1000);
    std::cout << "Сгенерирован поток из " << testStream.size() << " элементов\n";
    
    auto streamParts = streamGen.splitStream(testStream, 10.0);
    std::cout << "Поток разделен на " << streamParts.size() << " частей (шаг 10%)\n";
    
    // Тест HashFuncGen
    HashFuncGen hashGen;
    auto hashFunc = hashGen.generateHash();
    
    // Тест равномерности хеш-функции
    auto uniformityStats = hashGen.testUniformity(hashFunc, testStream, 1000);
    std::cout << "Тест равномерности хеш-функции:\n";
    std::cout << "  Среднее: " << uniformityStats.mean << "\n";
    std::cout << "  Стандартное отклонение: " << uniformityStats.stdDev << "\n";
    std::cout << "  Коэффициент вариации: " << uniformityStats.coefficientOfVariation << "\n\n";
    
    // Stage 2: Реализация и оценка точности HyperLogLog
    std::cout << "Stage 2: Реализация и оценка точности HyperLogLog...\n";
    
    // Выбор B: B=14 дает хороший баланс между точностью и памятью
    // 2^14 = 16384 регистров, каждый по 1 байт = ~16KB памяти
    // Теоретическая относительная ошибка: ~1.04/√(2^14) ≈ 0.0081 (0.81%)
    size_t B = 14;
    std::cout << "Выбран B = " << B << " (количество регистров = " << (1ULL << B) << ")\n";
    std::cout << "Теоретическая относительная ошибка: " << (1.04 / std::sqrt(1ULL << B)) << "\n\n";
    
    // Генерация нескольких потоков для статистики
    std::vector<EstimationStats> allStats;
    size_t numStreams = 5;
    size_t streamSize = 100000;
    double stepPercent = 5.0;  // Шаг 5%
    
    std::cout << "Генерация " << numStreams << " потоков по " << streamSize << " элементов...\n";
    
    for (size_t streamIdx = 0; streamIdx < numStreams; ++streamIdx) {
        std::cout << "Обработка потока " << (streamIdx + 1) << "/" << numStreams << "...\n";
        
        // Генерация нового потока
        RandomStreamGen gen(42 + streamIdx);
        std::vector<std::string> stream = gen.generateStream(streamSize);
        
        // Разделение потока на части
        auto parts = gen.splitStream(stream, stepPercent);
        
        // Создание HyperLogLog структуры
        HyperLogLog hll(B);
        auto hash = hashGen.generateHash();
        
        EstimationStats stats;
        
        // Обработка каждой части потока
        for (size_t partIdx = 0; partIdx < parts.size(); ++partIdx) {
            const auto& part = parts[partIdx];
            
            // Добавление элементов текущей части
            for (const auto& element : part) {
                hll.add(element, hash);
            }
            
            // Вычисление точного количества уникальных элементов
            size_t exactCount = exactUniqueCount(part);
            
            // Получение оценки
            double estimate = hll.estimate();
            
            stats.estimates.push_back(estimate);
            stats.exactCounts.push_back(exactCount);
            stats.streamSizes.push_back(part.size());
        }
        
        allStats.push_back(stats);
        
        // Сохранение результатов для каждого потока
        std::string filename = "stream_" + std::to_string(streamIdx) + "_results.csv";
        writeResultsToCSV(stats, filename);
        std::cout << "  Результаты сохранены в " << filename << "\n";
    }
    
    // Вычисление общей статистики
    std::cout << "\nВычисление статистики по всем потокам...\n";
    writeMultiStreamStats(allStats, "multi_stream_stats.csv");
    std::cout << "Общая статистика сохранена в multi_stream_stats.csv\n";
    
    // Вывод статистики
    std::cout << "\n=== Статистика оценок ===\n";
    for (size_t i = 0; i < allStats.size(); ++i) {
        const auto& stats = allStats[i];
        std::cout << "Поток " << (i + 1) << ":\n";
        std::cout << "  Средняя оценка: " << stats.meanEstimate() << "\n";
        std::cout << "  Стандартное отклонение: " << stats.stdDevEstimate() << "\n";
        std::cout << "  Средняя абсолютная ошибка: " << stats.meanError() << "\n";
        std::cout << "  Средняя относительная ошибка: " << (stats.relativeError() * 100) << "%\n";
    }
    
    // Stage 3: Анализ результатов
    std::cout << "\n=== Stage 3: Анализ результатов ===\n";
    
    // Вычисление теоретических границ
    double theoreticalStdDev1 = 1.04 / std::sqrt(1ULL << B);
    double theoreticalStdDev2 = 1.3 / std::sqrt(1ULL << B);
    
    std::cout << "Теоретические границы относительной ошибки:\n";
    std::cout << "  1.04/√(2^B) = " << theoreticalStdDev1 << " (" << (theoreticalStdDev1 * 100) << "%)\n";
    std::cout << "  1.3/√(2^B) = " << theoreticalStdDev2 << " (" << (theoreticalStdDev2 * 100) << "%)\n";
    
    // Вычисление практической относительной ошибки
    double avgRelativeError = 0.0;
    for (const auto& stats : allStats) {
        avgRelativeError += stats.relativeError();
    }
    avgRelativeError /= allStats.size();
    
    std::cout << "\nПрактическая средняя относительная ошибка: " 
              << (avgRelativeError * 100) << "%\n";
    
    if (avgRelativeError <= theoreticalStdDev2) {
        std::cout << "✓ Алгоритм укладывается в теоретические границы\n";
    } else {
        std::cout << "⚠ Алгоритм превышает теоретические границы\n";
    }
    
    std::cout << "\nАнализ стабильности оценок:\n";
    double avgStdDev = 0.0;
    for (const auto& stats : allStats) {
        avgStdDev += stats.stdDevEstimate();
    }
    avgStdDev /= allStats.size();
    std::cout << "  Среднее стандартное отклонение оценок: " << avgStdDev << "\n";
    
    std::cout << "\n=== Завершено ===\n";
    std::cout << "Для визуализации результатов запустите: python3 visualize.py\n";
    
    return 0;
}

