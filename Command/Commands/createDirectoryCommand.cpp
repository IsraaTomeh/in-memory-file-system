#include "Command/Commands/createDirectoryCommand.h"
#include <format>

CreateDirectoryCommand::CreateDirectoryCommand(std::string p): Command(std::move(p)) {}

Result CreateDirectoryCommand::validate() const {
    Result res = validatePath();
    if (!res.success){
        return res;
    }
    
    std::string name = lastPart(path);
    if (name.empty()){
        return {false, "Error: '/' already exists."};
    }

    if (!validateName(name)){
        return {false, std::format("Error: invalid directory name '{}'.", name)};
    }
    return {true, "OK"};
}

std::unique_ptr<Result> CreateDirectoryCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.createDirectory(path));
}
