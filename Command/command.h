#pragma once
#include "Model/FileSystem/fileSystem.h"
#include "Result/result.h"
#include <memory>
#include <string>

class Command {
protected:
    std::string path;
    explicit Command(std::string path);

    Result validatePath() const;
    static bool validateName(const std::string& name);
    static std::string lastPart(const std::string& path);

public:
    virtual Result validate() const = 0;
    virtual std::unique_ptr<Result> execute(FileSystem& fs) = 0;
    virtual ~Command() = default;
};