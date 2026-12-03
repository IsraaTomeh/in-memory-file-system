#include "Command/Commands/createDirectoryCommand.h"
#include <format>

CreateDirectoryCommand::CreateDirectoryCommand(std::string path)
    : Command(std::move(path)) {}

Result CreateDirectoryCommand::validate() const {
    Result result = validatePath();
    if (!result.success) {
        return result;
    }
    
    std::string name = lastPart(path);
    if (name.empty()) {
        return {false, "Error: the directory path must include a directory name."};
    }

    if (!validateName(name)) {
        return {false, std::format("Error: invalid directory name '{}'.", name)};
    }

    return {true, "OK"};
}

std::unique_ptr<Result> CreateDirectoryCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.createDirectory(path));
}
