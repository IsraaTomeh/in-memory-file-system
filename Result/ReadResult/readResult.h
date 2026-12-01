#pragma once
#include "Result/result.h"
#include <string>

struct ReadResult : public Result {
public:
    std::string data;
    size_t bytesRead;

    ReadResult(
        bool success = false,
        std::string message = "",
        std::string data = "",
        size_t bytesRead = 0);
        
    std::string toString() const override;
};