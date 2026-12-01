#include "Command/Commands/createFileCommand.h"

CreateFileCommand::CreateFileCommand(std::string path)
    : Command(std::move(path)) {}

Result CreateFileCommand::validate() const {
    Result result = validatePath();
    if (!result.success) {
        return result;
    }
    
    std::string name = lastPart(path);
    if (name.empty()) {
        return {false, "Error: the file path must include a file name."};
    }

    if (path.back() == '/') {
        return {false, "Error: the file path must not end with '/'."};
    }

    if (!validateName(name)) {
        return {false, "Error: invalid file name."};
    }

    return {true, "OK"};
}

std::unique_ptr<Result> CreateFileCommand::execute(FileSystem& fs) {
    return std::make_unique<Result>(fs.createFile(path));
}