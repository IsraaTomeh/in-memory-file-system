#include "Result/result.h"

Result::Result(bool success, std::string message)
    : success(success), message(std::move(message)) {}

std::string Result::toString() const {
    return message;
}
