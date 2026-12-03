#pragma once
#include <memory>
#include <string>
#include "Command/command.h"

class CreateFileCommand: public Command {
public:
    explicit CreateFileCommand(std::string path);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};