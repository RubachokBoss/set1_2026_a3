#ifndef RANDOM_STREAM_GEN_H
#define RANDOM_STREAM_GEN_H

#include <string>
#include <vector>
#include <random>
#include <functional>

class RandomStreamGen {
public:
    RandomStreamGen(size_t seed = std::random_device{}());
    std::string generateString();
    std::vector<std::string> generateStream(size_t size);
    std::vector<std::vector<std::string>> splitStream(const std::vector<std::string>& stream, 
                                                       double stepPercent = 10.0);
    std::vector<std::string> getStreamPart(const std::vector<std::string>& stream, 
                                           double percent);

private:
    std::mt19937 rng;
    std::uniform_int_distribution<size_t> lengthDist;
    std::uniform_int_distribution<size_t> charDist;
    static const std::string allowedChars;
    char getRandomChar();
};

#endif

