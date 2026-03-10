#pragma once
#include <memory>
#include <vector>

#include "lexer/lexer.hpp"
#include "nodes/astNode.hpp"
#include "nodes/defNode.hpp"
#include "nodes/exprNode.hpp"
#include "nodes/typeNode.hpp"
#include "nodes/valNode.hpp"
#include "nodes/astTree.hpp"
/**
 * Definition := Val | Var | Def
 * Val := 'val' Ident ':' Type '=' Expr
 * Var := 'var' Ident ':' Type '=' Expr
 * Def := 'def' Ident '(' [Ident : Type {',' Ident : Type}] ')'
 *
 *
 * Assignment := Ident '=' Expr
 *
 * Type := SimpleType
 * 	| (Type, Type)
 * 	| (Type, Type, Type)
 * 	| (Type => Type)
 * SimpleType := Long | Int | Float | Double | Boolean | Unit
 * BlockExpr := '{' Block '}'
 * Block := BlockStat {semi BlockStat}
 * BlockStat := Expr | Val | Var | Assignment
 * Literal := Number | true | false
 * 			| (Expr, Expr)
 * 			| (Expr, Expr, Expr)
 * 			| ((Ident ':' Type) => Expr)
 *
 */

/*
 * expression -> equation
 * 			   | ifStmt
 * ifStmt -> if '(' expression ')' expression [else expression]
 * equation -> comparison  ('==' comparison)*
 * comparison -> term ((bla bla) term)*
 * term    -> factor term1  === factor ((+ | -) factor)*
 * term1   -> ((+ | -) factor)*
 * factor  -> primary factor1 ===  primary ((/ | *) primary)*
 * factor1 -> ((/ | *) primary)*
 * primary -> literal
 * 			| ident '=' expression
 * 			| fcall
 * 			| '(' expression ')'
 * 			| '(' '(' ident ':' T ')' '=>' expr ')'
 * 			| '{' (expression | assignment | val | var)* '}'
 * call -> callable ('(' expression ')')*
 * callable -> ref
 * 			| '(' expression ')'
 * 			| '(' '(' ident ':' T ')' '=>' expr ')'
 *
 */


class Parser {
    size_t cursor_{0};
    std::vector<Token> tokens_;

    std::string file_name_;
    size_t end_;

    std::shared_ptr<AstNode> definition();
    std::shared_ptr<ValLike> valLike();
    std::shared_ptr<Expr> lambda();
    std::shared_ptr<Param> param();
	std::vector<std::shared_ptr<Param>> params();
    std::shared_ptr<Type> type();
    std::shared_ptr<Def> def();

    std::shared_ptr<Expr> expression();
    std::shared_ptr<Expr> assignment();
    std::shared_ptr<Expr> equality();
    std::shared_ptr<Expr> comparison();
    std::shared_ptr<Expr> term();
    std::shared_ptr<Expr> factor();
    std::shared_ptr<Expr> primary();
    std::shared_ptr<Expr> block();
    std::shared_ptr<BlockStmt> blockStmt();
    std::shared_ptr<Expr> ifStmt();
    std::shared_ptr<Expr> call();
    std::shared_ptr<Expr> tupleNth();

public:
    Token lookAhead(int);
    void ungetToken();
    Token getToken();
    Token peekToken();
    Token previous();
    bool match(TokenId);
    Token test(TokenId);

    std::shared_ptr<AstTree> parse();

    Parser(const std::vector<Token>& tokens, const std::string& fileName);
};
