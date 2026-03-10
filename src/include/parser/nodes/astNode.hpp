#pragma once
#include <iostream>
#include <list>
#include <memory>
#include <string>
#include <vector>

#include "json.hpp"
#include "lexer/lexer.hpp"
#include "tools/TranslationVisitor.hpp"

using ordjson = nlohmann::ordered_json;
class AstNode;
using subtrees_t = std::vector<std::shared_ptr<AstNode>>;

class Type;
class Scope;

class Visitable {
public:
    virtual ~Visitable() = default;
    virtual std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) = 0;
};

class AstNode : public Visitable {
public:
    size_t start, end;
    std::string attribute;
    subtrees_t subtrees;

    virtual std::string accept(TranslationVisitor* visitor) = 0;

    AstNode(size_t start, size_t end, const std::string& type,
            subtrees_t subtrees = {})
        : start(start), end(end), attribute(type), subtrees(subtrees) {
    }

    AstNode() = default;
};

class ScopeNode {
    friend class Scope;
    std::unordered_map<std::string, std::shared_ptr<AstNode>> main_table_{};

public:
    std::pair<std::shared_ptr<AstNode>, bool> insert(
        const std::pair<std::string, std::shared_ptr<AstNode>>& pair);
    ScopeNode() = default;
};
class Scope {
    std::list<ScopeNode> scopes{};

public:
    const std::string file_name;
    auto populate(const Token& tok, std::shared_ptr<AstNode> node)
        -> std::pair<std::shared_ptr<AstNode>, bool>;
    auto populate(const std::string& attr, std::shared_ptr<AstNode> node)
        -> std::pair<std::shared_ptr<AstNode>, bool>;
    void createScope();
    void removeScope();
    // auto findDef(const std::string& id) -> std::shared_ptr<AstNode>;
    auto find(const std::string& id) -> std::shared_ptr<AstNode>;
    Scope(const std::string& file_name) : file_name(file_name) {
    }
};
