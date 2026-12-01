#pragma once
#include <memory>
#include <string>
#include "Command/command.h"

class DeleteCommand: public Command {
public:
    explicit DeleteCommand(std::string path);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};