#ifndef HYPERLOGLOG_H
#define HYPERLOGLOG_H

#include <vector>
#include <string>
#include <functional>
#include <cmath>
#include <algorithm>
#include <cstdint>

class HyperLogLog {
public:
    explicit HyperLogLog(size_t B = 14);
    void add(const std::string& element, 
             const std::function<uint32_t(const std::string&)>& hashFunc);
    double estimate() const;
    void reset();
    size_t getRegisterCount() const { return registers.size(); }
    size_t getB() const { return B; }
    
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
};

size_t exactUniqueCount(const std::vector<std::string>& stream);

struct EstimationStats {
    std::vector<double> estimates;
    std::vector<size_t> exactCounts;
    std::vector<size_t> streamSizes;
    double meanEstimate() const;
    double stdDevEstimate() const;
    double meanError() const;
    double relativeError() const;
};

#endif

