#ifndef HASH_FUNC_GEN_H
#define HASH_FUNC_GEN_H

#include <string>
#include <cstdint>
#include <functional>
#include <vector>

class HashFuncGen {
public:
    HashFuncGen();
    std::function<uint32_t(const std::string&)> generatePolynomialHash();
    std::function<uint32_t(const std::string&)> generateFNVHash();
    std::function<uint32_t(const std::string&)> generateLinearHash();
    std::function<uint32_t(const std::string&)> generateHash();
    
    struct UniformityStats {
        double mean;
        double stdDev;
        double coefficientOfVariation;
        std::vector<size_t> bucketCounts;
    };
    
    UniformityStats testUniformity(
        const std::function<uint32_t(const std::string&)>& hashFunc,
        const std::vector<std::string>& testData,
        size_t numBuckets = 1000);

private:
    uint32_t polynomialHashImpl(const std::string& str, uint32_t base, uint32_t mod) const;
    uint32_t fnvHashImpl(const std::string& str) const;
    uint32_t linearHashImpl(const std::string& str, uint32_t a, uint32_t b) const;
    uint32_t polyBase;
    uint32_t polyMod;
    uint32_t linearA;
    uint32_t linearB;
    static const uint32_t FNV_OFFSET_BASIS = 2166136261u;
    static const uint32_t FNV_PRIME = 16777619u;
};

#endif

