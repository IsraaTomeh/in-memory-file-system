#include "Result/ReadResult/readResult.h"

ReadResult::ReadResult(bool s,
                       std::string message,
                       std::string data,
                       size_t bytesRead) :
    Result(s, std::move(message)),
    data(std::move(data)),
    bytesRead(bytesRead) {}

std::string ReadResult::toString() const {
    if (!success) {
        return message;
    }

    return data.empty() ? "(no data)" : data;
}