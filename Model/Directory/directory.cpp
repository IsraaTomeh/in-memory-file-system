#include "Model/Directory/directory.h"
#include <format>
#include <algorithm>

Directory::Directory(std::string name) : Node(std::move(name)) {}

bool Directory::hasChild(const std::string& childName) const {
    return findChild(childName) != nullptr;
}

bool Directory::isDirectory() const {
    return true;
}

bool Directory::isEmpty() const {
    return children.empty();
}

std::string Directory::getInfo() const {
    return std::format(
        "Type: Directory\n"
        "Name: {}\n"
        "Path: {}\n"
        "Items: {}", 
        (parent ? name : "/"),
        getPath(),
        children.size()
    );
}

std::unique_ptr<Node> Directory::removeChild(const std::string& childName) {
    const auto child = std::find_if(children.begin(), children.end(),
                                [&childName](const auto& node) {
                                    return node->getName() == childName;
                                });

    if (child == children.end()) {
        return nullptr;
    }

    std::unique_ptr<Node> deleted = std::move(*child);

    children.erase(child);

    deleted->setParent(nullptr);

    return deleted;
}

Node* Directory::findChild(const std::string& childName) const {

    const auto child = std::find_if(children.begin(), children.end(),
                                    [&childName](const auto& node) {
                                        return node->getName() == childName;
                                    });

    if (child == children.end()) {
        return nullptr;
    }

    return child->get();
}

bool Directory::addChild(std::unique_ptr<Node> node) {
    if (hasChild(node->getName())) {
        return false;
    }

    node->setParent(this);
    children.push_back(std::move(node));

    return true;
}

std::vector<const Node*> Directory::listChildren() const {
    std::vector<const Node*> List;
    for (const auto& child : children) {
        List.push_back(child.get());
    }

    return List;
}

size_t Directory::getChildCount() const {
    return children.size();
}