#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class InfoCommand : public Command {
public:
    explicit InfoCommand(std::string path);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};