#pragma once
#include <memory>
#include <string>
#include "Command/CommandRunner/commandRunner.h"
#include "Command/command.h"
#include "Model/FileSystem/fileSystem.h"
#include "Result/result.h"

class Console {
private:
    FileSystem fs;
    CommandRunner runner;

    // Read user input with a prompt message
    std::string prompt(const std::string& label);
    // Read and validate a non-negative integer from user input
    bool promptNumber(const std::string& label, size_t& out);
    // Parse a whole string as a non-negative integer (1-9 digits)
    static bool parseNumber(const std::string& text, size_t& out);

    void showMenu() const;
    std::unique_ptr<Command> readCommand(size_t choice);
    void printResult(const Result& result) const;
public:
    void run();
};