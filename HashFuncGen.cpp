#include "HashFuncGen.h"
#include <random>
#include <cmath>
#include <algorithm>
#include <numeric>

HashFuncGen::HashFuncGen() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> dist(1, UINT32_MAX);
    
    polyBase = dist(gen);
    polyMod = UINT32_MAX;
    linearA = dist(gen);
    linearB = dist(gen);
}

std::function<uint32_t(const std::string&)> HashFuncGen::generatePolynomialHash() {
    uint32_t base = polyBase;
    uint32_t mod = polyMod;
    
    return [this, base, mod](const std::string& str) -> uint32_t {
        return polynomialHashImpl(str, base, mod);
    };
}

std::function<uint32_t(const std::string&)> HashFuncGen::generateFNVHash() {
    return [this](const std::string& str) -> uint32_t {
        return fnvHashImpl(str);
    };
}

std::function<uint32_t(const std::string&)> HashFuncGen::generateLinearHash() {
    uint32_t a = linearA;
    uint32_t b = linearB;
    
    return [this, a, b](const std::string& str) -> uint32_t {
        return linearHashImpl(str, a, b);
    };
}

std::function<uint32_t(const std::string&)> HashFuncGen::generateHash() {
    return generatePolynomialHash();
}

HashFuncGen::UniformityStats HashFuncGen::testUniformity(
    const std::function<uint32_t(const std::string&)>& hashFunc,
    const std::vector<std::string>& testData,
    size_t numBuckets) {
    
    UniformityStats stats;
    stats.bucketCounts.resize(numBuckets, 0);
    
    if (testData.empty()) {
        stats.mean = 0.0;
        stats.stdDev = 0.0;
        stats.coefficientOfVariation = 0.0;
        return stats;
    }
    
    for (const auto& str : testData) {
        uint32_t hash = hashFunc(str);
        size_t bucket = static_cast<size_t>(hash) % numBuckets;
        stats.bucketCounts[bucket]++;
    }
    double expected = static_cast<double>(testData.size()) / numBuckets;
    stats.mean = expected;
    
    double variance = 0.0;
    for (size_t count : stats.bucketCounts) {
        double diff = static_cast<double>(count) - expected;
        variance += diff * diff;
    }
    variance /= numBuckets;
    stats.stdDev = std::sqrt(variance);
    
    stats.coefficientOfVariation = (stats.mean > 0.0) ? 
        (stats.stdDev / stats.mean) : 0.0;
    
    return stats;
}

uint32_t HashFuncGen::polynomialHashImpl(const std::string& str, 
                                         uint32_t base, 
                                         uint32_t mod) const {
    uint64_t hash = 0;
    for (char c : str) {
        hash = (hash * base + static_cast<unsigned char>(c)) % mod;
    }
    return static_cast<uint32_t>(hash);
}

uint32_t HashFuncGen::fnvHashImpl(const std::string& str) const {
    uint32_t hash = FNV_OFFSET_BASIS;
    for (char c : str) {
        hash ^= static_cast<unsigned char>(c);
        hash *= FNV_PRIME;
    }
    return hash;
}

uint32_t HashFuncGen::linearHashImpl(const std::string& str, 
                                     uint32_t a, 
                                     uint32_t b) const {
    uint64_t hash = 0;
    for (char c : str) {
        hash = (a * hash + static_cast<unsigned char>(c) + b) % UINT32_MAX;
    }
    return static_cast<uint32_t>(hash);
}

