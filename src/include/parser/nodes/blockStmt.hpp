#pragma once

#include "astNode.hpp"

class BlockStmt : public AstNode {
public:
    BlockStmt(size_t start, size_t end, const std::string& attribute,
              subtrees_t subtrees)
        : AstNode(start, end, attribute, subtrees) {
    }
};
