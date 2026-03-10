#pragma once
#include "astNode.hpp"
#include "typeNode.hpp"
class Root : public AstNode {
public:
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        for (auto& sub : subtrees) { sub->visit(scope); }
        return std::make_shared<UnitType>();
    }
    std::string accept(TranslationVisitor* visitor) override {
        std::string program{};
        for (auto& sub : subtrees) { program += sub->accept(visitor); }
		return program;
    }
    Root(size_t start, size_t end) : AstNode(start, end, "root", {}) {
    }
};
