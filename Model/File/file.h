#pragma once
#include "Model/Node/node.h"
#include <string>
#include <format>

class File : public Node {
private:
    std::string content;
    bool readOnly;
public:
    File(std::string content);

    size_t size() const;

    bool isReadOnly() const;
    void setReadOnly(bool value);

    std::string read(size_t offset,size_t length) const;
    bool write(size_t offset, const std::string& data);

    bool isDirectory() const override;
    std::string getInfo() const override;
};