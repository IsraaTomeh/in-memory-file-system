#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class ReadCommand : public Command {
private:
    size_t offset;
    size_t length;

public:
    ReadCommand(std::string path, size_t offset, size_t length);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};