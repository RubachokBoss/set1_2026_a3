#include "RandomStreamGen.h"
#include <algorithm>

const std::string RandomStreamGen::allowedChars = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-";

RandomStreamGen::RandomStreamGen(size_t seed) 
    : rng(seed), lengthDist(1, 30), charDist(0, allowedChars.size() - 1) {
}

std::string RandomStreamGen::generateString() {
    size_t length = lengthDist(rng);
    std::string result;
    result.reserve(length);
    
    for (size_t i = 0; i < length; ++i) {
        result += getRandomChar();
    }
    
    return result;
}

std::vector<std::string> RandomStreamGen::generateStream(size_t size) {
    std::vector<std::string> stream;
    stream.reserve(size);
    
    for (size_t i = 0; i < size; ++i) {
        stream.push_back(generateString());
    }
    
    return stream;
}

std::vector<std::vector<std::string>> RandomStreamGen::splitStream(
    const std::vector<std::string>& stream, double stepPercent) {
    
    std::vector<std::vector<std::string>> parts;
    
    if (stream.empty() || stepPercent <= 0.0 || stepPercent > 100.0) {
        return parts;
    }
    
    size_t stepSize = static_cast<size_t>(stream.size() * stepPercent / 100.0);
    if (stepSize == 0) stepSize = 1;
    
    for (size_t i = stepSize; i <= stream.size(); i += stepSize) {
        std::vector<std::string> part(stream.begin(), stream.begin() + i);
        parts.push_back(part);
    }
    
    if (stream.size() % stepSize != 0) {
        parts.push_back(stream);
    }
    
    return parts;
}

std::vector<std::string> RandomStreamGen::getStreamPart(
    const std::vector<std::string>& stream, double percent) {
    
    if (percent <= 0.0) return {};
    if (percent >= 100.0) return stream;
    
    size_t size = static_cast<size_t>(stream.size() * percent / 100.0);
    return std::vector<std::string>(stream.begin(), stream.begin() + size);
}

char RandomStreamGen::getRandomChar() {
    return allowedChars[charDist(rng)];
}

