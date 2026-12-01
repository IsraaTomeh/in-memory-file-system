#include "Command/Commands/setReadOnlyCommand.h"

SetReadOnlyCommand::SetReadOnlyCommand(std::string path, bool value)
    : Command(std::move(path)),
      value(value) {}

Result SetReadOnlyCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> SetReadOnlyCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.setReadOnly(path, value));
}