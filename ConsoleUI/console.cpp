#include "console.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include "Command/Commands/createDirectoryCommand.h"
#include "Command/Commands/createFileCommand.h"
#include "Command/Commands/deleteCommand.h"
#include "Command/Commands/infoCommand.h"
#include "Command/Commands/listCommand.h"
#include "Command/Commands/readCommand.h"
#include "Command/Commands/renameCommand.h"
#include "Command/Commands/setReadOnlyCommand.h"
#include "Command/Commands/writeCommand.h"

// Read user input with a prompt message
std::string Console::prompt(const std::string& label) {
    std::cout << label;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// Parse a whole string as a non-negative integer (1-9 digits)
bool Console::parseNumber(const std::string& text, size_t& out) {
    bool isDigit = std::all_of(
        text.begin(),
        text.end(),
        [](unsigned char c) {
            return std::isdigit(c);
        }
    );

    if (text.empty() || text.size() > 9 || !isDigit) {
        return false;
    }

    out = std::stoul(text);
    return true;
}

// Read and validate a non-negative integer from user input
bool Console::promptNumber(const std::string& label, size_t& val) {
    if (!parseNumber(prompt(label), val)) {
        std::cout << "[Fail] Error: enter a number (0-9).\n";
        return false;
    }

    return true;
}

void Console::showMenu() const {
    std::cout << "\n------In-Memory File System ------\n"
                 "1. Create file\n"
                 "2. Create directory\n"
                 "3. Read file\n"
                 "4. Write file\n"
                 "5. Rename\n"
                 "6. Delete\n"
                 "7. List directory\n"
                 "8. Info\n"
                 "9. Set/clear read-only\n"
                 "0. Exit\n> ";
}

std::unique_ptr<Command> Console::readCommand(size_t choice) {

    switch (choice) {
        case 1:
            return std::make_unique<CreateFileCommand>(prompt("File path: "));
        case 2:
            return std::make_unique<CreateDirectoryCommand>(prompt("Directory path: "));
        case 3: {
            std::string path = prompt("File path: ");
            size_t offset, length;
            if (!promptNumber("Offset: ", offset) ||
                !promptNumber("Length: ", length)) {
                return nullptr;
            }

            return std::make_unique<ReadCommand>(path, offset, length);
        }

        case 4: {
            std::string path = prompt("File path: ");
            size_t offset;
            if (!promptNumber("Offset: ", offset)) {
                return nullptr;
            }

            std::string data = prompt("Data: ");

            return std::make_unique<WriteCommand>(path, offset, data);
        }
        case 5: {
            std::string path = prompt("Path: ");
            std::string newName = prompt("New name: ");

            return std::make_unique<RenameCommand>(path, newName);
        }
        case 6:
            return std::make_unique<DeleteCommand>(prompt("Path: "));
        case 7:
            return std::make_unique<ListCommand>(prompt("Directory path: "));
        case 8:
            return std::make_unique<InfoCommand>(prompt("Path: "));
        case 9: {
            std::string path = prompt("File path: ");
            std::string val = prompt("Read-only? (y/n): ");

            if (val != "y" && val != "n") {
                std::cout << "[Fail] Error: enter y or n.\n";
                return nullptr;
            }

            return std::make_unique<SetReadOnlyCommand>(path, val == "y");
        }

        default:
            std::cout << "[Fail] Error: invalid choice.\n";
            return nullptr;
    }
}

void Console::printResult(const Result& result) const {
    std::cout << std::format(
        "{}{}\n",
        result.success ? "[Success] " : "[Fail] ",
        result.toString()
    );
}

void Console::run() {
    while (true) {
        showMenu();

        std::string input;
        if (!std::getline(std::cin, input)){
            break;
        }

        size_t choice;
        if (!parseNumber(input, choice)) {
            std::cout << "[Fail] Error: invalid choice.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        std::unique_ptr<Command> cmd = readCommand(choice);
        if (cmd) {
            printResult(*runner.run(*cmd, fs));
        }
    }

    std::cout << "Exiting...\n";
}