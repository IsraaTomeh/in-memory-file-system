#include "Model/Node/node.h"
#include "Model/Directory/directory.h"

Node::Node(const std::string& name, Directory* parent)
    : name(name), parent(parent) {}

const std::string& Node::getName() const {
    return name;
}

void Node::setName(const std::string& name) {
    this->name = name;
}

Directory* Node::getParent() const {
    return parent;
}

void Node::setParent(Directory* parent) {
    this->parent = parent;
}

std::string Node::getPath() const {
    if (!parent) {
        return "/";
    }

    std::string path = parent->getPath();
    if (path != "/") {
        path += "/";
    }

    return path + name;
}



