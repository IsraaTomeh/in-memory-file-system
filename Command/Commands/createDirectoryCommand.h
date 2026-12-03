#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class CreateDirectoryCommand : public Command {
public:
    explicit CreateDirectoryCommand(std::string path);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};
