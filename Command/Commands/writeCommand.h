#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class WriteCommand : public Command {
private:
    size_t offset;
    std::string data;

public:
    WriteCommand(std::string path, size_t offset, std::string data);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};