#include "Command/Commands/deleteCommand.h"

DeleteCommand::DeleteCommand(std::string path)
    : Command(std::move(path)) {}

Result DeleteCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> DeleteCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.removeEntry(path));
}