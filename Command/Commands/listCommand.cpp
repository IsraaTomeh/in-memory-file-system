#include "Command/Commands/listCommand.h"

ListCommand::ListCommand(std::string path)
    : Command(std::move(path)) {}

Result ListCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> ListCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.listEntry(path));
}
