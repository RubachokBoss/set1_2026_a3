#ifndef HYPERLOGLOG_IMPROVED_H
#define HYPERLOGLOG_IMPROVED_H

#include <vector>
#include <string>
#include <functional>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <bitset>

class HyperLogLogImproved {
public:
    explicit HyperLogLogImproved(size_t B = 14);
    void add(const std::string& element, 
             const std::function<uint32_t(const std::string&)>& hashFunc);
    double estimate() const;
    void reset();
    size_t getRegisterCount() const { return m; }
    size_t getB() const { return B; }
    size_t getMemoryUsage() const;
    
    struct RegisterStats {
        size_t maxValue;
        double meanValue;
        size_t zeroCount;
    };
    
    RegisterStats getRegisterStats() const;

private:
    size_t B;
    size_t m;
    std::vector<uint8_t> registers;
    double alpha() const;
    double getCorrectionFactor(double rawEstimate) const;
    uint8_t countLeadingZeros(uint32_t value) const;
    uint8_t getRegister(size_t index) const;
    void setRegister(size_t index, uint8_t value);
    double smallRangeCorrection(size_t zeroRegisters) const;
};

#endif

