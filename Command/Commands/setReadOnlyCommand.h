#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class SetReadOnlyCommand : public Command {
private:
    bool value;

public:
    SetReadOnlyCommand(std::string path, bool value);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};