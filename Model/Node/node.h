#pragma once
#include <string>

class Directory;

class Node {
protected:
    std::string name;
    Directory* parent;

public:
    explicit Node(const std::string& name, Directory* parent = nullptr);
    virtual ~Node() = default;

    const std::string& getName() const;
    void setName(const std::string& name);

    Directory* getParent() const;
    void setParent(Directory* parent);

    virtual bool isDirectory() const = 0;
    virtual std::string getInfo() const = 0;
    std::string getPath() const;
};
