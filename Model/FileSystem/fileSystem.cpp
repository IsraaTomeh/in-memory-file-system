#include "Model/FileSystem/fileSystem.h"
#include <format>
#include <sstream>

FileSystem::FileSystem() : root(std::make_unique<Directory>("/")) {}

Result FileSystem::createFile(const std::string& path) {
    return createEntry(path, false);
}

Result FileSystem::createDirectory(const std::string& path) {
    return createEntry(path, true);
}

ReadResult FileSystem::readEntry(const std::string& path,
                                 size_t offset,
                                 size_t length) const {
    Node* node = resolve(path);
    Result check = validateRead(node, offset);
    if (!check.success) {
        return {false, check.message};
    }

    File* file = static_cast<File*>(node);
    std::string data = file->read(offset, length);
    size_t bytesRead = data.size();

    return {true, "read successfully.", std::move(data), bytesRead};
}

Result FileSystem::writeEntry(const std::string& path,
                              std::size_t offset,
                              const std::string& data
) {
    Node* node = resolve(path);
    Result check = validateWrite(node, offset); 
    if (!check.success) {
        return check;
    }

    File* file = static_cast<File*>(node);
    file->write(offset, data);
    return {true, "written successfully."};
}

Result FileSystem::renameEntry(const std::string& path,
                               const std::string& newName) {
    Node* node = resolve(path);
    Result check = validateRename(node, newName); 
    if (!check.success) {
        return check;
    }

    node->setName(newName);
    return {true, "renamed successfully."};
}

Result FileSystem::removeEntry(const std::string& path) {
    Node* node = resolve(path);
    Result check = validateRemove(node);
    if (!check.success) {
        return check;
    }

    const bool isDirectory = node->isDirectory();
    node->getParent()->removeChild(node->getName());

    return {true, isDirectory ? "directory deleted successfully."
                              : "file deleted successfully."};
    
}

Result FileSystem::listEntry(const std::string& path) {
    Node* node = resolve(path);
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (!node->isDirectory()) {
        return {false, "Error: not a directory."};
    }

    auto list = static_cast<Directory*>(node)->listChildren();

    std::string result;
    for (auto* item : list) {
        result += item->isDirectory() ? "[d] " : "[f] ";
        result += item->getName();
    }

    return {true, result};
}

Result FileSystem::getInfoEntry(const std::string& path) {
    Node* node = resolve(path);
    if (!node) {
        return {false, "Error: no path found."};
    }

    return {true, node->getInfo()};
}

Result FileSystem::setReadOnly(const std::string& path, bool value) {
    Node* node = resolve(path);
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (node->isDirectory()) {
        return {false, "Error: can't set read_only to a directory."};
    }

    File* file = static_cast<File*>(node);
    file->setReadOnly(value);

    return {true, "set successfully."};
}

Node* FileSystem::resolve(const std::string& path) const {
    if (!validPathSyntax(path)) {
        return nullptr;
    }

    Node* node = root.get();
    for (const auto& n : splitPath(path)) {
        if (!node->isDirectory()) {
            return nullptr;
        }
        node = static_cast<Directory*>(node)->findChild(n);
        if (!node) {
            return nullptr;
        }
    }

    return node;
}

bool FileSystem::validName(const std::string& name) {
    return !name.empty() &&
           name != "." &&
           name != ".." &&
           name.find('/') == std::string::npos;
}

bool FileSystem::validPathSyntax(const std::string& name) {
    return !name.empty() && name[0] == '/';
}

std::vector<std::string> FileSystem::splitPath(const std::string& path)
{
    std::vector<std::string> parts;
    std::istringstream stream(path);
    std::string part;

    while (std::getline(stream, part, '/')) {
        if (!part.empty()) {
            parts.push_back(part);
        }
    }

    return parts;
}

Result FileSystem::createEntry(const std::string& path, bool isDirectory) {
    if (!validPathSyntax(path)) {
        return {false, "Error: path must start with '/'."};
    }

    auto pathParts = splitPath(path);
    if (pathParts.empty()) {
        return {false, "Error: '/' is already exist."};
    }

    std::string newName = pathParts.back();
    if (!validName(newName)) {
        return {false, std::format("Error: Invalid name {}.", newName)};
    }

    pathParts.pop_back();

    Node* currentNode = root.get();
    for (const auto& part : pathParts) {
        if (!currentNode->isDirectory()) {
            return {false, std::format(
                "Error: {} is not a directory.",
                currentNode->getName()
            )};
        }

        currentNode = static_cast<Directory*>(currentNode)->findChild(part);
        if (!currentNode) {
            return {false, "Error: parent not found."};
        }

        if (!currentNode->isDirectory()) {
            return {false, std::format(
                "Error: {} is not a directory.",
                currentNode->getName()
            )};
        }
    }
    
    Directory* parentDirectory = static_cast<Directory*>(currentNode);
    if (parentDirectory->hasChild(newName)) {
        return {false, std::format("Error: {} is already exist", newName)};
    }

    std::unique_ptr<Node> newNode;
    if (isDirectory) {
        newNode = std::make_unique<Directory>(newName);
    }
    else {
        newNode = std::make_unique<File>(newName);
    }

    parentDirectory->addChild(std::move(newNode));

    return {
        true,
        isDirectory 
            ? std::format("{} directory created successfully", newName)
            : std::format("{} file created successfully", newName)
    };
}

// Validate read operation (Helper function)
Result FileSystem::validateRead(const Node* node, size_t offset) const {
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (node->isDirectory()) {
        return {false, "Error: can not read a directory."};
    }

    if (offset > static_cast<const File*>(node)->size()) {
        return {false, "Error: offset exceeded file size."};
    }

    return {true};
}

// Validate write operation (Helper function)
Result FileSystem::validateWrite(const Node* node, size_t offset) const {
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (node->isDirectory()) {
        return {false, "Error: can not write on a directory."};
    }

    const File* file = static_cast<const File*>(node);

    if (file->isReadOnly()) {
        return {false, "Error: file is read_only."};
    }

    if (offset > file->size()) {
        return {false, "Error: offset exceeded file size."};
    }

    return {true};
}

// Validate rename operation (Helper function)
Result FileSystem::validateRename(const Node* node,
                                  const std::string& newName) const {
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (root.get() == node) {
        return {false, "Error: root can't renamed."};
    }

    if (!node->isDirectory() && static_cast<const File*>(node)->isReadOnly()) {
        return {false, "Error: file is read_only."};
    }

    if (!validName(newName)) {
        return {false, "Error: Invalid Name"};
    }

    if (node->getParent()->hasChild(newName)) {
        return {false, std::format("Error: {} already exist.", newName)};
    }

    return {true};
}

// Validate remove operation (Helper function)
Result FileSystem::validateRemove(const Node* node) const {
    if (!node) {
        return {false, "Error: no path found."};
    }

    if (root.get() == node) {
        return {false, "Error: root can't removed."};
    }

    if (node->isDirectory()) {
        if (!static_cast<const Directory*>(node)->isEmpty()) {
            return {false, "Error: directory is not empty."};
        }
    }
    else if (static_cast<const File*>(node)->isReadOnly()) {
        return {false, "Error: file is read_only."};
    }

    return {true};
}