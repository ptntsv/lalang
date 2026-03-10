#pragma once
#include "defNode.hpp"
#include "exprNode.hpp"
#include "valLike.hpp"
class Ref : public Expr, public std::enable_shared_from_this<Ref> {
public:
    Token tok;
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        auto node = scope->find(tok.attribute);
        if (!node)
            throw AccurateException(scope->file_name,
                                   "not found: " + tok.attribute, tok.line,
                                   tok.column);
        if (auto expr = std::dynamic_pointer_cast<Expr>(node))
            return expr->visit(scope);
        if (auto def = std::dynamic_pointer_cast<Def>(node)) {
            std::shared_ptr<Type> domain_type = std::make_shared<NothingType>();
            if (def->params.size() == 1) {
                domain_type = def->params[0]->visit(scope);
            } else if (def->params.size() > 1) {
                domain_type = def->params[def->params.size() - 1]->visit(scope);
                for (int i = def->params.size() - 2; i >= 0; i--) {
                    domain_type = std::make_shared<Tuple2Type>(
                        def->params[i]->visit(scope), domain_type);
                }
            }
            return std::make_shared<FuncType>(0, 0, domain_type, def->retType);
        }
        if (auto param = std::dynamic_pointer_cast<Param>(node)) {
            return param->type;
        }
        if (auto valr = std::dynamic_pointer_cast<ValLike>(node)) {
            return valr->type;
        }
        return node->visit(scope);
    }
	std::string accept(TranslationVisitor* visitor) override {
		return visitor->translateRef(shared_from_this());
	}
    Ref(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr.ref", {}), tok(tok) {
    }
};
