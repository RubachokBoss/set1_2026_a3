#include "HyperLogLogImproved.h"
#include <cmath>

HyperLogLogImproved::HyperLogLogImproved(size_t B) : B(B) {
    if (B < 4 || B > 16) {
        this->B = 14;
    }
    m = 1ULL << this->B;
    size_t bitsNeeded = m * 5;
    size_t bytesNeeded = (bitsNeeded + 7) / 8;
    registers.assign(bytesNeeded, 0);
}

void HyperLogLogImproved::add(const std::string& element,
                               const std::function<uint32_t(const std::string&)>& hashFunc) {
    uint32_t hash = hashFunc(element);
    
    size_t index = hash >> (32 - B);
    uint32_t mask = (1ULL << (32 - B)) - 1;
    uint32_t remainingBits = hash & mask;
    uint8_t leadingZeros = countLeadingZeros(remainingBits);
    
    uint8_t currentValue = getRegister(index);
    if (leadingZeros > currentValue) {
        setRegister(index, leadingZeros);
    }
}

double HyperLogLogImproved::estimate() const {
    double sum = 0.0;
    size_t zeroRegisters = 0;
    
    for (size_t i = 0; i < m; ++i) {
        uint8_t val = getRegister(i);
        if (val == 0) {
            zeroRegisters++;
        }
        sum += 1.0 / (1ULL << val);
    }
    
    double rawEstimate = alpha() * m * m / sum;
    
    return getCorrectionFactor(rawEstimate);
}

void HyperLogLogImproved::reset() {
    std::fill(registers.begin(), registers.end(), 0);
}

size_t HyperLogLogImproved::getMemoryUsage() const {
    return registers.size();
}

HyperLogLogImproved::RegisterStats HyperLogLogImproved::getRegisterStats() const {
    RegisterStats stats;
    stats.maxValue = 0;
    stats.zeroCount = 0;
    double sum = 0.0;
    
    for (size_t i = 0; i < m; ++i) {
        uint8_t val = getRegister(i);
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

double HyperLogLogImproved::alpha() const {
    switch (m) {
        case 16: return 0.673;
        case 32: return 0.697;
        case 64: return 0.709;
        default: return 0.7213 / (1.0 + 1.079 / m);
    }
}

double HyperLogLogImproved::getCorrectionFactor(double rawEstimate) const {
    if (rawEstimate <= 2.5 * m) {
        size_t zeroRegisters = 0;
        for (size_t i = 0; i < m; ++i) {
            if (getRegister(i) == 0) zeroRegisters++;
        }
        if (zeroRegisters > 0) {
            return smallRangeCorrection(zeroRegisters);
        }
    }
    
    if (rawEstimate > (1.0 / 30.0) * (1ULL << 32)) {
        return -(1ULL << 32) * std::log(1.0 - rawEstimate / (1ULL << 32));
    }
    
    return rawEstimate;
}

double HyperLogLogImproved::smallRangeCorrection(size_t zeroRegisters) const {
    double logRatio = std::log(static_cast<double>(m) / zeroRegisters);
    return m * logRatio * (1.0 + 0.01 / m);
}

uint8_t HyperLogLogImproved::countLeadingZeros(uint32_t value) const {
    if (value == 0) {
        return 32 - B;
    }
    
    int maxBits = 32 - B;
    uint8_t count = 0;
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

uint8_t HyperLogLogImproved::getRegister(size_t index) const {
    size_t bitOffset = index * 5;
    size_t byteIndex = bitOffset / 8;
    size_t bitIndex = bitOffset % 8;
    if (byteIndex >= registers.size()) {
        return 0;
    }
    uint8_t value = 0;
    for (int i = 0; i < 5; ++i) {
        size_t currentByte = byteIndex + (bitIndex + i) / 8;
        size_t currentBit = (bitIndex + i) % 8;
        if (currentByte >= registers.size()) break;
        if (registers[currentByte] & (1 << (7 - currentBit))) {
            value |= (1 << (4 - i));
        }
    }
    return value;
}

void HyperLogLogImproved::setRegister(size_t index, uint8_t value) {
    size_t bitOffset = index * 5;
    size_t byteIndex = bitOffset / 8;
    size_t bitIndex = bitOffset % 8;
    if (byteIndex >= registers.size()) {
        return;
    }
    for (int i = 0; i < 5; ++i) {
        size_t currentByte = byteIndex + (bitIndex + i) / 8;
        size_t currentBit = (bitIndex + i) % 8;
        if (currentByte >= registers.size()) break;
        if (value & (1 << (4 - i))) {
            registers[currentByte] |= (1 << (7 - currentBit));
        } else {
            registers[currentByte] &= ~(1 << (7 - currentBit));
        }
    }
}

