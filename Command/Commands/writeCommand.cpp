#include "Command/Commands/writeCommand.h"

WriteCommand::WriteCommand(std::string path, size_t offset, std::string data)
    : Command(std::move(path)),
      offset(offset),
      data(std::move(data)) {}

Result WriteCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> WriteCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.writeEntry(path, offset, data));
}