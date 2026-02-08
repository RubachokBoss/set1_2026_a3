#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <cmath>
#include "RandomStreamGen.h"
#include "HashFuncGen.h"
#include "HyperLogLog.h"
#include "HyperLogLogImproved.h"

void writeComparisonResults(const std::vector<EstimationStats>& standardStats,
                           const std::vector<EstimationStats>& improvedStats,
                           const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }
    
    file << "Step,ExactCount,StandardEstimate,ImprovedEstimate,StandardError,ImprovedError\n";
    
    size_t maxSteps = std::max(standardStats[0].estimates.size(), 
                               improvedStats[0].estimates.size());
    
    for (size_t step = 0; step < maxSteps; ++step) {
        size_t exact = (step < standardStats[0].exactCounts.size()) ? 
                      standardStats[0].exactCounts[step] : 0;
        
        double stdEst = (step < standardStats[0].estimates.size()) ? 
                       standardStats[0].estimates[step] : 0.0;
        double impEst = (step < improvedStats[0].estimates.size()) ? 
                       improvedStats[0].estimates[step] : 0.0;
        
        double stdError = std::abs(static_cast<double>(exact) - stdEst);
        double impError = std::abs(static_cast<double>(exact) - impEst);
        
        file << step << "," << exact << "," 
             << std::fixed << std::setprecision(2) << stdEst << ","
             << impEst << "," << stdError << "," << impError << "\n";
    }
    
    file.close();
}

int main() {
    std::cout << "=== Stage 4: Улучшенная версия HyperLogLog ===\n\n";
    
    // Параметры
    size_t B = 14;
    size_t numStreams = 5;
    size_t streamSize = 100000;
    double stepPercent = 5.0;
    
    std::cout << "Сравнение стандартной и улучшенной версий алгоритма\n";
    std::cout << "Параметры: B=" << B << ", потоков=" << numStreams 
              << ", размер потока=" << streamSize << "\n\n";
    
    HashFuncGen hashGen;
    std::vector<EstimationStats> standardStats;
    std::vector<EstimationStats> improvedStats;
    
    // Обработка потоков
    for (size_t streamIdx = 0; streamIdx < numStreams; ++streamIdx) {
        std::cout << "Обработка потока " << (streamIdx + 1) << "/" << numStreams << "...\n";
        
        RandomStreamGen gen(42 + streamIdx);
        std::vector<std::string> stream = gen.generateStream(streamSize);
        auto parts = gen.splitStream(stream, stepPercent);
        auto hash = hashGen.generateHash();
        
        // Стандартная версия
        HyperLogLog hll(B);
        EstimationStats stdStats;
        
        // Улучшенная версия
        HyperLogLogImproved hllImproved(B);
        EstimationStats impStats;
        
        for (size_t partIdx = 0; partIdx < parts.size(); ++partIdx) {
            const auto& part = parts[partIdx];
            
            // Сброс для новой части (для корректного сравнения)
            hll.reset();
            hllImproved.reset();
            
            for (const auto& element : part) {
                hll.add(element, hash);
                hllImproved.add(element, hash);
            }
            
            size_t exactCount = exactUniqueCount(part);
            double stdEstimate = hll.estimate();
            double impEstimate = hllImproved.estimate();
            
            stdStats.estimates.push_back(stdEstimate);
            stdStats.exactCounts.push_back(exactCount);
            stdStats.streamSizes.push_back(part.size());
            
            impStats.estimates.push_back(impEstimate);
            impStats.exactCounts.push_back(exactCount);
            impStats.streamSizes.push_back(part.size());
        }
        
        standardStats.push_back(stdStats);
        improvedStats.push_back(impStats);
    }
    
    // Сравнение памяти
    HyperLogLog hll(B);
    HyperLogLogImproved hllImproved(B);
    
    std::cout << "\n=== Сравнение использования памяти ===\n";
    std::cout << "Стандартная версия:\n";
    std::cout << "  Количество регистров: " << hll.getRegisterCount() << "\n";
    std::cout << "  Размер памяти: " << (hll.getRegisterCount() * sizeof(uint8_t)) 
              << " байт (" << (hll.getRegisterCount() * sizeof(uint8_t) / 1024.0) << " KB)\n";
    
    std::cout << "Улучшенная версия:\n";
    std::cout << "  Количество регистров: " << hllImproved.getRegisterCount() << "\n";
    std::cout << "  Размер памяти: " << hllImproved.getMemoryUsage() 
              << " байт (" << (hllImproved.getMemoryUsage() / 1024.0) << " KB)\n";
    
    double memoryReduction = (1.0 - static_cast<double>(hllImproved.getMemoryUsage()) / 
                             (hll.getRegisterCount() * sizeof(uint8_t))) * 100.0;
    std::cout << "  Экономия памяти: " << memoryReduction << "%\n";
    
    // Сравнение точности
    std::cout << "\n=== Сравнение точности ===\n";
    
    double stdAvgError = 0.0, impAvgError = 0.0;
    double stdAvgRelError = 0.0, impAvgRelError = 0.0;
    
    for (size_t i = 0; i < standardStats.size(); ++i) {
        stdAvgError += standardStats[i].meanError();
        impAvgError += improvedStats[i].meanError();
        stdAvgRelError += standardStats[i].relativeError();
        impAvgRelError += improvedStats[i].relativeError();
    }
    
    stdAvgError /= standardStats.size();
    impAvgError /= improvedStats.size();
    stdAvgRelError /= standardStats.size();
    impAvgRelError /= improvedStats.size();
    
    std::cout << "Стандартная версия:\n";
    std::cout << "  Средняя абсолютная ошибка: " << stdAvgError << "\n";
    std::cout << "  Средняя относительная ошибка: " << (stdAvgRelError * 100) << "%\n";
    
    std::cout << "Улучшенная версия:\n";
    std::cout << "  Средняя абсолютная ошибка: " << impAvgError << "\n";
    std::cout << "  Средняя относительная ошибка: " << (impAvgRelError * 100) << "%\n";
    
    double accuracyImprovement = ((stdAvgRelError - impAvgRelError) / stdAvgRelError) * 100.0;
    std::cout << "  Улучшение точности: " << accuracyImprovement << "%\n";
    
    // Сохранение результатов для визуализации
    writeComparisonResults(standardStats, improvedStats, "comparison_standard_vs_improved.csv");
    std::cout << "\nРезультаты сравнения сохранены в comparison_standard_vs_improved.csv\n";
    
    std::cout << "\n=== Завершено ===\n";
    
    return 0;
}

