#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class RenameCommand : public Command {
private:
    std::string newName;

public:
    RenameCommand(std::string path, std::string newName);

    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};