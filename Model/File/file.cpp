#include "Model/File/file.h"
#include "string"

File::File(std::string content)
    : Node(std::move(content)), readOnly(false) {}

size_t File::size() const {
    return content.size();
}

bool File::isReadOnly() const {
    return readOnly;
}

void File::setReadOnly(bool value) {
    readOnly = value;
}

std::string File::read(size_t offset, size_t length) const {
    return content.substr(offset, length);
}

bool File::write(size_t offset, const std::string& data) {
    // To enforce read-only check 
    if (readOnly) {
        return false;
    }

    if (offset > content.size()) {
        return false;
    }
    
    content.replace(offset, data.size(), data);
    return true;
}

bool File::isDirectory() const {
    return false;
}

std::string File::getInfo() const {
    return std::format(
        "Type: File\n"
        "Name: {}\n"
        "Path: {}\n"
        "Size: {} bytes\n"
        "Read-only: {}",
        name, getPath(), content.size(), readOnly ? "yes" : "no");
}