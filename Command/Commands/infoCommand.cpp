#include "Command/Commands/infoCommand.h"

InfoCommand::InfoCommand(std::string path)
    : Command(std::move(path)) {}

Result InfoCommand::validate() const {
    return validatePath();
}

std::unique_ptr<Result> InfoCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.getInfoEntry(path));
}