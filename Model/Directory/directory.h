#pragma once
#include "Model/Node/node.h"
#include <vector>
#include <memory>
#include <string>

class Directory: public Node {
private:
    std::vector<std::unique_ptr<Node>> children;
    
public:
    Directory(std::string name);

    bool hasChild(const std::string& childName) const;
    Node* findChild(const std::string& childName) const;

    bool addChild(std::unique_ptr<Node> node);
    std::unique_ptr<Node> removeChild(const std::string& childName);

    bool isDirectory() const override;
    std::string getInfo() const override;

    bool isEmpty() const;
    std::vector<const Node*> listChildren() const;
    size_t getChildCount() const;
};