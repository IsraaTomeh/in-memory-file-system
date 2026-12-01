#include "Command/Commands/renameCommand.h"

RenameCommand::RenameCommand(std::string path, std::string newName)
    : Command(std::move(path)),
      newName(std::move(newName)) {}

Result RenameCommand::validate() const {
    Result result = validatePath();
    if (!result.success) {
        return result;
    }

    if (!validateName(newName)) {
        return {false, "Error: invalid newName."};
    }

    return {true, "OK"};
}

std::unique_ptr<Result> RenameCommand::execute(FileSystem& fs) {
    Result result = validate();

    if (!result.success) {
        return std::make_unique<Result>(result);
    }

    return std::make_unique<Result>(fs.renameEntry(path, newName));
}