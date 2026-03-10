#pragma once
#include "astNode.hpp"
#include "blockStmt.hpp"
#include "exprNode.hpp"
#include "identNode.hpp"
#include "typeNode.hpp"

class ValLike : public BlockStmt {
public:
    std::shared_ptr<Identifier> ident;
    std::shared_ptr<Type> type;
    std::shared_ptr<Expr> e;

    ValLike(size_t start, std::shared_ptr<Identifier> ident,
            std::shared_ptr<Type> type, const std::string& attribute,
            std::shared_ptr<Expr> e)
        : BlockStmt(start, e->end, attribute, {ident, type, e}),
          ident(ident),
          type(type),
          e(e) {
    }
};
