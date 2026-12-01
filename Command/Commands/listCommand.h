#pragma once
#include "Command/command.h"
#include <memory>
#include <string>

class ListCommand : public Command {
public:
    explicit ListCommand(std::string path);
    Result validate() const override;
    std::unique_ptr<Result> execute(FileSystem& fs) override;
};
