#include <memory>
#include <sstream>

#include "TranslationVisitor.hpp"
#include "lexer/lexer.hpp"
#include "parser/nodes/callNode.hpp"
#include "parser/nodes/exprNode.hpp"
#include "parser/nodes/ifNode.hpp"
#include "parser/nodes/literalNode.hpp"
#include "parser/nodes/refNode.hpp"
#include "parser/nodes/rootNode.hpp"
#include "parser/nodes/valNode.hpp"
#include "parser/nodes/varNode.hpp"

class CppVisitor : public TranslationVisitor {
    size_t global_cnt{};
    bool is_global() const {
        return global_cnt == 0;
    }

    std::string statement(const std::string& stat) {
        return stat + ";\n";
    }
    std::string lambda(const std::string& body,
                       const std::string& params = "") {
        std::string code{};
        code += (is_global() ? "[]" : "[=]");
        code += "(" + params + ") {\n";
        code += body;
        code += "}";
        return code;
    }
    std::shared_ptr<Block> block(std::shared_ptr<BlockStmt> node) {
        if (auto blck = std::dynamic_pointer_cast<Block>(node)) { return blck; }
        return std::make_shared<Block>(node->start, node->end,
                                       std::vector{node});
    }
    std::string returnable(std::shared_ptr<AstNode> node) {
        if (auto blck = std::dynamic_pointer_cast<Block>(node)) {
            global_cnt++;
            std::string code{};
            for (size_t i = 0; i < blck->stmts.size(); i++) {
                if (i + 1 == blck->stmts.size()) {
                    code += statement(returnable(blck->stmts[i]));
                } else {
                    code += statement(blck->stmts[i]->accept(this));
                }
            }
            global_cnt--;
            return "return " + lambda(code) + "()";
        }
        if (auto if_expr = std::dynamic_pointer_cast<IfExpr>(node)) {
            global_cnt++;
            std::string code{};
            code += "if(";
            code += if_expr->cond->accept(this);
            code += "){\n";
            code += statement(returnable(if_expr->then));
            code += "}";
            if (if_expr->otherwise) {
                code += "else{\n";
                code += statement(returnable(if_expr->then));
                code += "}";
            }
            global_cnt--;
            return code;
        }
        return "return " + node->accept(this);
    }

public:
    std::string translateRoot(std::shared_ptr<Root> root) override {
        return "";
    }

    std::string translateVal(std::shared_ptr<Val> val) override {
        global_cnt++;
        std::string code{"const "};
        if (val->type->to_string() == "unit") {
            code += "int ";
        } else {
            code += val->type->accept(this) + " ";
        }
        code += val->ident->accept(this) + "=";
        auto new_expr = block(val->e);
        if (val->type->to_string() == "unit") {
            new_expr->stmts.push_back(std::make_shared<IntLiteral>(
                Token(INTEGER_LITERAL, 0, 0, 0, "0")));
        }
        std::string body{};
        for (size_t i = 0; i < new_expr->stmts.size(); i++) {
            if (i + 1 == new_expr->stmts.size()) {
                body += statement(returnable(new_expr->stmts[i]));
                break;
            }
            body += statement(new_expr->stmts[i]->accept(this));
        }
        global_cnt--;
        code += lambda(body) + "()";
        if (is_global()) return statement(code);
        return code;
    }

    std::string translateVar(std::shared_ptr<Var> var) override {
        global_cnt++;
        std::string code{};
        if (var->type->to_string() == "unit") {
            code = "int ";
        } else {
            code = var->type->accept(this) + " ";
        }
        code += var->ident->accept(this) + "=";
        auto new_expr = block(var->e);
        if (var->type->to_string() == "unit") {
            new_expr->stmts.push_back(std::make_shared<IntLiteral>(
                Token(INTEGER_LITERAL, 0, 0, 0, "0")));
        }
        std::string body{};
        for (size_t i = 0; i < new_expr->stmts.size(); i++) {
            if (i + 1 == new_expr->stmts.size()) { body += "return "; }
            body += statement(new_expr->stmts[i]->accept(this));
        }
        global_cnt--;
        code += lambda(body) + "()";
        if (is_global()) return statement(code);
        return code;
    }

    std::string translateType(std::shared_ptr<Type> type) override {
        return "";
    }

    std::string translateIntType(std::shared_ptr<IntType> intType) override {
        return "int";
    }

    std::string translateLongType(std::shared_ptr<LongType> longType) override {
        return "long";
    }

    std::string translateFloatType(
        std::shared_ptr<FloatType> floatType) override {
        return "float";
    }

    std::string translateDoubleType(
        std::shared_ptr<DoubleType> doubleType) override {
        return "double";
    }

    std::string translateUnitType(std::shared_ptr<UnitType> unitType) override {
        return "void";
    }

    std::string translateBooleanType(
        std::shared_ptr<BooleanType> booleanType) override {
        return "bool";
    }

    std::string translateNothingType(
        std::shared_ptr<NothingType> nothingType) override {
        return "";
    }

    std::string translateTuple2Type(
        std::shared_ptr<Tuple2Type> tuple2Type) override {
        return "std::tuple<" + tuple2Type->first->accept(this) + "," +
               tuple2Type->second->accept(this) + ">";
    }

    std::string translateTuple3Type(
        std::shared_ptr<Tuple3Type> tuple3Type) override {
        return "std::tuple<" + tuple3Type->first->accept(this) + "," +
               tuple3Type->second->accept(this) + "," +
               tuple3Type->third->accept(this) + ">";
    }

    std::string translateFuncType(std::shared_ptr<FuncType> funcType) override {
        std::string code{};
        code += "std::function<";
        code += funcType->range->accept(this) + "(";
        code += funcType->domain->accept(this) + ")>";
        return code;
    }

    std::string translateDef(std::shared_ptr<Def> def) override {
        global_cnt++;
        std::string code{};
        code += def->retType->accept(this);
        code += ' ';
        code += def->ident->accept(this);
        if (def->ident->accept(this) == "main") {
            code +=
                "(int agrc, char** argv){\n"
                "int arg = std::stoi(argv[1]);\n";
        } else {
            code += '(';
            for (size_t i = 0; i < def->params.size(); i++) {
                code += def->params[i]->accept(this);
                if (i + 1 < def->params.size()) code += ',';
            }
            code += "){\n";
        }
        if (def->retType->to_string() == "unit") {
            code += statement(block(def->body)->accept(this));
        } else {
            code += statement(returnable(block(def->body)));
        }
        code += "}";
        global_cnt--;
        return code;
    }

    std::string translateParam(std::shared_ptr<Param> param) override {
        return param->type->accept(this) + " " + param->ident->accept(this);
    }

    std::string translateIdentifier(
        std::shared_ptr<Identifier> identifier) override {
        return identifier->tok.attribute;
    }

    std::string translateIntLiteral(
        std::shared_ptr<IntLiteral> intLiteral) override {
        return intLiteral->tok.attribute;
    }

    std::string translateLongLiteral(
        std::shared_ptr<LongLiteral> longLiteral) override {
        return longLiteral->tok.attribute;
    }

    std::string translateFloatLiteral(
        std::shared_ptr<FloatLiteral> floatLiteral) override {
        return floatLiteral->tok.attribute;
    }

    std::string translateDoubleLiteral(
        std::shared_ptr<DoubleLiteral> doubleLiteral) override {
        std::stringstream ss;
        ss << doubleLiteral->value;
        return ss.str();
    }

    std::string translateBooleanLiteral(
        std::shared_ptr<BooleanLiteral> booleanLiteral) override {
        return booleanLiteral->tok.attribute;
    }

    std::string translateUnitLiteral(
        std::shared_ptr<UnitLiteral> unitLiteral) override {
        return unitLiteral->tok.attribute;
    }

    std::string translateTuple2Literal(
        std::shared_ptr<Tuple2Literal> tuple2Literal) override {
        return tuple2Literal->tupleType->accept(this) + "{" +
               tuple2Literal->first->accept(this) + "," +
               tuple2Literal->second->accept(this) + "}";
    }

    std::string translateTuple3Literal(
        std::shared_ptr<Tuple3Literal> tuple3Literal) override {
        return tuple3Literal->tupleType->accept(this) + "{" +
               tuple3Literal->first->accept(this) + "," +
               tuple3Literal->second->accept(this) + ", " +
               tuple3Literal->third->accept(this) + "}";
    }

    std::string translateExpr(std::shared_ptr<Expr> expr) override {
    }

    std::string translateOperator(std::shared_ptr<Operator> op) override {
        return op->tok.attribute;
    }

    std::string translateBinaryExpr(std::shared_ptr<BinaryExpr> e) override {
        return e->left->accept(this) + e->op->accept(this) +
               e->right->accept(this);
    }

    std::string translateRef(std::shared_ptr<Ref> ref) override {
        return ref->tok.attribute;
    }

    std::string translateNothing(std::shared_ptr<Nothing> nothing) override {
    }

    std::string translateLambda(std::shared_ptr<Lambda> l) override {
        std::string params{};
        for (size_t i = 0; i < l->params.size(); i++) {
            params += l->params[i]->accept(this);
            if (i + 1 < l->params.size()) params += ",";
        }
        return lambda(statement(returnable(l->e)), params);
    }

    std::string translateBlock(std::shared_ptr<Block> block) override {
        global_cnt++;
        std::string body{};
        for (size_t i = 0; i < block->stmts.size(); i++) {
            body += statement(block->stmts[i]->accept(this));
        }
        global_cnt--;
        return body;
    }

    std::string translateBlockStmt(
        std::shared_ptr<BlockStmt> blockStmt) override {
    }

    std::string translateCall(std::shared_ptr<Call> call) override {
        std::string code{};
        if (auto ref = std::dynamic_pointer_cast<Ref>(call->fun)) {
            if (ref->tok.attribute == "first" ||
                ref->tok.attribute == "second" ||
                ref->tok.attribute == "third") {
                std::string prefix = {};
                if (ref->tok.attribute == "first") prefix = "std::get<0>";
                if (ref->tok.attribute == "second") prefix = "std::get<1>";
                if (ref->tok.attribute == "third") prefix = "std::get<2>";
                return statement(prefix + "(" + call->args[0]->accept(this) +
                                 ")");
            }
        }
        code += call->fun->accept(this);
        code += "(";
        for (size_t i = 0; i < call->args.size(); i++) {
            code += call->args[i]->accept(this);
            if (i + 1 < call->args.size()) { code += ","; }
        }
        code += ")";
        return code;
    }

    std::string translateAssignment(
        std::shared_ptr<Assignment> assignment) override {
    }

    std::string translateIfExpr(std::shared_ptr<IfExpr> ifExpr) override {
        std::string code{};
        code += "if(";
        code += ifExpr->cond->accept(this);
        code += ")";
        code += "{\n";

        code += statement(block(ifExpr->then)->accept(this));
        code += "}";
        if (ifExpr->otherwise) {
            code += "else{\n";
            code += statement(block(ifExpr->otherwise)->accept(this));
            code += "}";
        }
        return code;
    }
};
