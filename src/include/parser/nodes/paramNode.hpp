#pragma once

#include "astNode.hpp"
#include "identNode.hpp"
#include "typeNode.hpp"

class Param : public AstNode, public std::enable_shared_from_this<Param> {
public:
    std::shared_ptr<Identifier> ident;
    std::shared_ptr<Type> type;

    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return type;
    }
	std::string accept(TranslationVisitor* visitor) override {
		return visitor->translateParam(shared_from_this());
	}
    Param(std::shared_ptr<Identifier> ident, std::shared_ptr<Type> type)
        : AstNode(ident->start, type->end, "param", {ident, type}),
          ident(ident),
          type(type) {
    }
};
