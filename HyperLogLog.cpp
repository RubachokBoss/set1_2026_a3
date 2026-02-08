#include "HyperLogLog.h"
#include <unordered_set>
#include <numeric>
#include <algorithm>

HyperLogLog::HyperLogLog(size_t B) : B(B) {
    if (B < 4 || B > 16) {
        this->B = 14;
    }
    m = 1ULL << this->B;
    registers.assign(m, 0);
}

void HyperLogLog::add(const std::string& element,
                      const std::function<uint32_t(const std::string&)>& hashFunc) {
    uint32_t hash = hashFunc(element);
    size_t index = hash >> (32 - B);
    uint32_t mask = (1ULL << (32 - B)) - 1;
    uint32_t remainingBits = hash & mask;
    uint8_t leadingZeros = countLeadingZeros(remainingBits);
    if (leadingZeros > registers[index]) {
        registers[index] = leadingZeros;
    }
}

double HyperLogLog::estimate() const {
    double sum = 0.0;
    size_t zeroRegisters = 0;
    for (size_t i = 0; i < m; ++i) {
        if (registers[i] == 0) {
            zeroRegisters++;
        }
        sum += 1.0 / (1ULL << registers[i]);
    }
    double rawEstimate = alpha() * m * m / sum;
    return getCorrectionFactor(rawEstimate);
}

void HyperLogLog::reset() {
    std::fill(registers.begin(), registers.end(), 0);
}

HyperLogLog::RegisterStats HyperLogLog::getRegisterStats() const {
    RegisterStats stats;
    stats.maxValue = 0;
    stats.zeroCount = 0;
    double sum = 0.0;
    
    for (uint8_t val : registers) {
        if (val > stats.maxValue) {
            stats.maxValue = val;
        }
        if (val == 0) {
            stats.zeroCount++;
        }
        sum += val;
    }
    
    stats.meanValue = sum / m;
    return stats;
}

double HyperLogLog::alpha() const {
    switch (m) {
        case 16: return 0.673;
        case 32: return 0.697;
        case 64: return 0.709;
        default: return 0.7213 / (1.0 + 1.079 / m);
    }
}

double HyperLogLog::getCorrectionFactor(double rawEstimate) const {
    if (rawEstimate <= 2.5 * m) {
        size_t zeroRegisters = 0;
        for (uint8_t val : registers) {
            if (val == 0) zeroRegisters++;
        }
        if (zeroRegisters > 0) {
            return m * std::log(static_cast<double>(m) / zeroRegisters);
        }
    }
    if (rawEstimate > (1.0 / 30.0) * (1ULL << 32)) {
        return -(1ULL << 32) * std::log(1.0 - rawEstimate / (1ULL << 32));
    }
    return rawEstimate;
}

uint8_t HyperLogLog::countLeadingZeros(uint32_t value) const {
    if (value == 0) {
        return 32 - B;
    }
    uint8_t count = 0;
    int maxBits = 32 - B;
    uint32_t mask = 1ULL << (maxBits - 1);
    for (int i = 0; i < maxBits; ++i) {
        if (value & mask) {
            break;
        }
        count++;
        mask >>= 1;
    }
    return count + 1;
}

size_t exactUniqueCount(const std::vector<std::string>& stream) {
    std::unordered_set<std::string> uniqueSet(stream.begin(), stream.end());
    return uniqueSet.size();
}

double EstimationStats::meanEstimate() const {
    if (estimates.empty()) return 0.0;
    double sum = std::accumulate(estimates.begin(), estimates.end(), 0.0);
    return sum / estimates.size();
}

double EstimationStats::stdDevEstimate() const {
    if (estimates.size() < 2) return 0.0;
    
    double mean = meanEstimate();
    double variance = 0.0;
    
    for (double est : estimates) {
        double diff = est - mean;
        variance += diff * diff;
    }
    
    variance /= (estimates.size() - 1);
    return std::sqrt(variance);
}

double EstimationStats::meanError() const {
    if (estimates.size() != exactCounts.size()) return 0.0;
    
    double sumError = 0.0;
    for (size_t i = 0; i < estimates.size(); ++i) {
        sumError += std::abs(static_cast<double>(exactCounts[i]) - estimates[i]);
    }
    
    return sumError / estimates.size();
}

double EstimationStats::relativeError() const {
    if (estimates.size() != exactCounts.size()) return 0.0;
    
    double sumRelError = 0.0;
    for (size_t i = 0; i < estimates.size(); ++i) {
        if (exactCounts[i] > 0) {
            sumRelError += std::abs(static_cast<double>(exactCounts[i]) - estimates[i]) 
                          / exactCounts[i];
        }
    }
    
    return sumRelError / estimates.size();
}

