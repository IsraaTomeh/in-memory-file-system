#pragma once
#include <string>
#include <memory>
#include "Model/File/file.h"
#include "Model/Node/node.h"
#include "Result/result.h"
#include "Result/ReadResult/readResult.h"
#include "Model/Directory/directory.h"

class FileSystem {
private:
   std::unique_ptr<Directory> root;

   Node* resolve(const std::string& path) const;
   static std::vector<std::string> splitPath(const std::string& path);
   static bool validName(const std::string& name);
   static bool validPathSyntax(const std::string& path);
   Result createEntry(const std::string& path, bool isDirectory);

   Result validateRename(const Node* node, const std::string& newName) const;
   Result validateRead(const Node* node, size_t offset) const;
   Result validateWrite(const Node* node, size_t offset) const;
   Result validateRemove(const Node* node) const;

public:
   FileSystem();

   Result createFile(const std::string& path);
   Result createDirectory(const std::string& path);

   ReadResult readEntry(const std::string& path, size_t offset, size_t length) const;
   Result writeEntry(const std::string& path, size_t offset, const std::string& data);

   Result renameEntry(const std::string& path, const std::string& newName);
   Result removeEntry(const std::string& path);

   Result listEntry(const std::string& path);
   Result getInfoEntry(const std::string& path);

   Result setReadOnly(const std::string& path, bool value);
};
