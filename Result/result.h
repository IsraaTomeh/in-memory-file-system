#pragma once
#include <string>

struct Result{
    bool success;
    std::string message;

    Result(bool success = false, std::string message = "");

    virtual ~Result() = default;
    virtual std::string toString() const;
};