#include "parser/parser.hpp"

#include <memory>
#include <stack>

#include "lexer/lexer.hpp"
#include "parser/nodes/assignmentNode.hpp"
#include "parser/nodes/astNode.hpp"
#include "parser/nodes/callNode.hpp"
#include "parser/nodes/exprNode.hpp"
#include "parser/nodes/ifNode.hpp"
#include "parser/nodes/literalNode.hpp"
#include "parser/nodes/refNode.hpp"
#include "parser/nodes/typeNode.hpp"
#include "parser/nodes/varNode.hpp"
#include "tools/exceptions.hpp"

void to_json(ordjson& j, std::shared_ptr<AstNode> n) {
    if (!n) return;
    j = ordjson{{"start", std::to_string(n->start)},
                {"end", std::to_string(n->end)},
                {"type", n->attribute},
                {"subtrees", n->subtrees}};
}

Token Parser::test(TokenId id) {
    auto current = getToken();
    if (current.id != id) {
        throw AccurateException(file_name_,
                                "expect " + tokenIdToString(id) + ", got " +
                                    tokenIdToString(current.id),
                                current.line, current.column - 1);
    }
    return current;
}

Token Parser::getToken() {
    if (cursor_ >= tokens_.size()) { return Token(END, cursor_, -1, -1); }
    return tokens_[cursor_++];
}

bool Parser::match(TokenId id) {
    if (getToken().id == id) { return true; }
    ungetToken();
    return false;
}
void Parser::ungetToken() {
    if (cursor_ > 0) cursor_--;
}
Token Parser::lookAhead(int k) {
    if (cursor_ + k >= tokens_.size()) { return Token(END, cursor_, -1, -1); }
    return tokens_[cursor_ + k];
}
Token Parser::peekToken() {
    return lookAhead(0);
}

Token Parser::previous() {
    return lookAhead(-1);
}
std::shared_ptr<Expr> Parser::tupleNth() {
	cout << 123 << endl;
    auto nth = test(IDENTIFIER);
    test(LPAREN);
    auto e1 = expression();
    test(RPAREN);
    return std::make_shared<Call>(std::make_shared<Ref>(nth),
                                  std::vector<std::shared_ptr<Expr>>{e1});
}
std::shared_ptr<ValLike> Parser::valLike() {
    auto start = peekToken().start;
    auto valOrVar = getToken().id;

    auto ident = std::make_shared<Identifier>(test(IDENTIFIER));
    std::shared_ptr<Type> tp{nullptr};
    test(COLON);
    tp = type();
    test(ASSIGN);
    auto e = expression();
    if (valOrVar == VAL) return std::make_shared<Val>(start, ident, tp, e);
    return std::make_shared<Var>(start, ident, tp, e);
}
std::shared_ptr<Def> Parser::def() {
    auto start = peekToken().start;
    test(DEF);
    auto ident = std::make_shared<Identifier>(test(IDENTIFIER));
    test(LPAREN);
    std::vector<std::shared_ptr<Param>> params{};
    for (;;) {
        if (match(RPAREN)) break;
        params.push_back(param());
        if (peekToken().id != COMMA) {
            test(RPAREN);
            break;
        }
        test(COMMA);
    }
    test(COLON);
    auto tp = type();
    test(ASSIGN);
    auto e = expression();
    return std::make_shared<Def>(start, lookAhead(-1).end(), ident, params, tp,
                                 e);
}

std::vector<std::shared_ptr<Param>> Parser::params() {
    std::vector<std::shared_ptr<Param>> params{};
    test(LPAREN);
    for (;;) {
        if (match(RPAREN)) break;
        params.push_back(param());
        if (peekToken().id != COMMA) {
            test(RPAREN);
            break;
        }
        test(COMMA);
    }
    return params;
}
std::shared_ptr<Type> Parser::type() {
    auto current = getToken();
    switch (current.id) {
        case LPAREN: {
            auto t1 = type();
            if (peekToken().id == IMPLY) {
                std::stack<std::shared_ptr<Type>> types{};
                types.push(t1);
                while (match(IMPLY)) { types.push(type()); }
                size_t end = test(RPAREN).end();
                while (types.size() > 1) {
                    auto range = types.top();
                    types.pop();
                    auto domain = types.top();
                    types.pop();
                    types.push(std::make_shared<FuncType>(current.start, end,
                                                          domain, range));
                }
                return types.top();
            }
            test(COMMA);
            auto type2 = type();
            if (match(RPAREN)) return std::make_shared<Tuple2Type>(t1, type2);
            test(COMMA);
            auto type3 = type();
            test(RPAREN);
            return std::make_shared<Tuple3Type>(t1, type2, type3);
        }
        case INT:
            return std::make_shared<IntType>(current);
        case LONG:
            return std::make_shared<LongType>(current);
        case FLOAT:
            return std::make_shared<FloatType>(current);
        case DOUBLE:
            return std::make_shared<DoubleType>(current);
        case BOOLEAN:
            return std::make_shared<BooleanType>(current);
        case UNIT:
            return std::make_shared<UnitType>(current);
        default:
            return nullptr;
    }
}

std::shared_ptr<Param> Parser::param() {
    auto ident = std::make_shared<Identifier>(test(IDENTIFIER));
    test(COLON);
    auto tp = type();
    return std::make_shared<Param>(ident, tp);
}

std::shared_ptr<Expr> Parser::expression() {
    switch (peekToken().id) {
        case IF:
            return ifStmt();
        default:
            return equality();
    }
}
std::shared_ptr<Expr> Parser::call() {
    auto startTok = peekToken();
    auto ahead1 = lookAhead(1);
    auto ahead2 = lookAhead(2);
    auto ahead3 = lookAhead(3);
    std::shared_ptr<Expr> callable{nullptr};
    switch (startTok.id) {
        case IDENTIFIER: {
            if (ahead1.id == ASSIGN) return assignment();
            callable = std::make_shared<Ref>(test(IDENTIFIER));
            break;
        }
        case LPAREN: {
            if (ahead1.id == LPAREN &&
                (ahead3.id == COLON || ahead2.id == RPAREN)) {
                callable = lambda();
            } else {
                test(LPAREN);
                callable = expression();
                if (match(COMMA)) {
                    auto e2 = expression();
                    if (match(RPAREN))
                        return std::make_shared<Tuple2Literal>(
                            startTok.start, lookAhead(-1).end(), callable, e2);
                    test(COMMA);
                    auto e3 = expression();
                    test(RPAREN);
                    return std::make_shared<Tuple3Literal>(
                        startTok.start, previous().end(), callable, e2, e3);
                }
                test(RPAREN);
            }
            break;
        }
        default:
            throw AccurateException(file_name_, "Unexpected token",
                                    startTok.line, startTok.column);
    }
    if (peekToken().id != LPAREN) return callable;
    while (match(LPAREN)) {
        std::vector<std::shared_ptr<Expr>> args{};
        while (!match(RPAREN)) {
            args.push_back(expression());
            if (!match(COMMA)) {
                test(RPAREN);
                break;
            }
        }
        callable = std::make_shared<Call>(callable, args);
    }
    return callable;
}
std::shared_ptr<Expr> Parser::ifStmt() {
    auto start = test(IF).start;
    test(LPAREN);
    auto cond = expression();
    test(RPAREN);
    auto then = expression();
    std::shared_ptr<Expr> otherwise{nullptr};
    if (match(ELSE)) { otherwise = expression(); }
    return std::make_shared<IfExpr>(start, cond, then, otherwise);
}
std::shared_ptr<Expr> Parser::assignment() {
    auto id = std::make_shared<Identifier>(test(IDENTIFIER));
    test(ASSIGN);
    auto expr = expression();
    return std::make_shared<Assignment>(id->start, expr->end, id, expr);
}
std::shared_ptr<Expr> Parser::equality() {
    auto expr = comparison();
    while (match(EQUAL)) {
        auto op = previous();
        auto comp = comparison();
        expr = std::make_shared<BinaryExpr>(expr, op, comp);
    }
    return expr;
}
std::shared_ptr<Expr> Parser::comparison() {
    auto expr = term();
    while (match(GREATER) || match(GREATER_EQUAL) || match(LESS) ||
           match(LESS_EQUAL)) {
        auto op = previous();
        auto t = term();
        expr = std::make_shared<BinaryExpr>(expr, op, t);
    }
    return expr;
}
std::shared_ptr<Expr> Parser::term() {
    auto expr = factor();
    while (match(PLUS) || match(MINUS)) {
        auto op = previous();
        auto f = factor();
        expr = std::make_shared<BinaryExpr>(expr, op, f);
    }
    return expr;
}
std::shared_ptr<Expr> Parser::factor() {
    auto expr = primary();
    while (match(STAR) || match(SLASH)) {
        auto op = previous();
        auto p = primary();
        expr = std::make_shared<BinaryExpr>(expr, op, p);
    }
    return expr;
}
std::shared_ptr<Expr> Parser::primary() {
    auto current = getToken();
    auto start = current.start;
    switch (current.id) {
        case TRUE:
        case FALSE:
            return std::make_shared<BooleanLiteral>(current);
        case INTEGER_LITERAL: {
            if (*current.attribute.rbegin() == 'l' ||
                *current.attribute.rbegin() == 'L')
                return std::make_shared<LongLiteral>(current);
            return std::make_shared<IntLiteral>(current);
        }
        case FLOATING_POINT_LITERAL: {
            if (*current.attribute.rbegin() == 'd' ||
                *current.attribute.rbegin() == 'D')
                return std::make_shared<DoubleLiteral>(current);
            return std::make_shared<FloatLiteral>(current);
        }
        case FIRST:
        case SECOND:
        case THIRD:
            return tupleNth();
        case LPAREN:
        case IDENTIFIER: {
            ungetToken();
            return call();
        }
        case LCBRACKET: {
            return block();
        }

        default:
            return nullptr;
    }
}
std::shared_ptr<Expr> Parser::lambda() {
    auto start = test(LPAREN).start;
    auto ps = params();
    test(IMPLY);
    auto e = expression();
    test(RPAREN);
    return std::make_shared<Lambda>(start, previous().end(), ps, e);
}
std::shared_ptr<Expr> Parser::block() {
    auto start{previous().start};
    Token prevStmt{peekToken()};
    std::vector<std::shared_ptr<BlockStmt>> stmts{};
    for (;;) {
        if (match(RCBRACKET)) break;
        auto s = blockStmt();
        stmts.push_back(s);
        if (!match(SEMICOLON) && peekToken().line <= prevStmt.line) {
            throw AccurateException(
                file_name_, "expect NL or SEMICOLON between block statements",
                peekToken().line, peekToken().column);
        }
        prevStmt = peekToken();
    }
    return std::make_shared<Block>(start, previous().end(), stmts);
}
std::shared_ptr<BlockStmt> Parser::blockStmt() {
    switch (peekToken().id) {
        case VAL:
        case VAR:
            return valLike();
        default:
            return expression();
    }
}
std::shared_ptr<AstNode> Parser::definition() {
    switch (peekToken().id) {
        case VAL:
        case VAR:
            return valLike();
        case DEF:
            return def();
        default:
            throw AccurateException(file_name_, "expect definition",
                                    peekToken().line, peekToken().column);
    }
}
std::shared_ptr<AstTree> Parser::parse() {
    // for (auto& t : tokens_) {
    //     cout << std::string(t);
    //     cout << " line: " << t.column;
    //     cout << endl;
    // }
    auto root_node = std::make_shared<Root>(0, tokens_.back().start - 1);
    auto ast = std::make_shared<AstTree>(file_name_, root_node);
    // TODO: remove implicit behavior with match()
    // and move into sep function
    for (;;) {
        ast->add_subtree(definition());
        auto prev = lookAhead(-1);
        if (peekToken().id == END) break;
        if (peekToken().id == SEMICOLON) {
            test(SEMICOLON);
        } else if (prev.line >= peekToken().line) {
            throw AccurateException(file_name_,
                                    "expect NL or SEMICOLON between statements",
                                    peekToken().line, peekToken().column);
        }
    }
    return ast;
}

Parser::Parser(const std::vector<Token>& tokens, const std::string& fileName)
    : tokens_(tokens), file_name_(fileName), end_(tokens.rbegin()->start + 1) {
}
