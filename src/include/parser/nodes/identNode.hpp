#pragma once
#include "astNode.hpp"
#include "lexer/lexer.hpp"

class Identifier : public AstNode, public std::enable_shared_from_this<Identifier> {
public:
    Token tok;

    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
		return nullptr;
	}
	std::string accept(TranslationVisitor* visitor) override {
		return visitor->translateIdentifier(shared_from_this());
	}
    Identifier(const Token& tok)
        : AstNode(tok.start, tok.end(), "ident", {}), tok(tok) {
    }
};
