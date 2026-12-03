#include "Command/Commands/readCommand.h"

ReadCommand::ReadCommand(std::string path, size_t offset, size_t length)
    : Command(std::move(path)),
      offset(offset), 
      length(length) {}

Result ReadCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> ReadCommand::execute(FileSystem& fs) {
    return std::make_unique<ReadResult>(fs.readEntry(path, offset, length));
}