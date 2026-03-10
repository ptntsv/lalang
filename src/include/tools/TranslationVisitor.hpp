#pragma once

#include <memory>
#include <string>

#include "parser/nodes/nodesDecl.hpp"

class TranslationVisitor {
public:
    virtual ~TranslationVisitor() = default;

    virtual std::string translateRoot(std::shared_ptr<Root> root) = 0;

    virtual std::string translateVal(std::shared_ptr<Val> val) = 0;
    virtual std::string translateVar(std::shared_ptr<Var> var) = 0;

    virtual std::string translateType(std::shared_ptr<Type> type) = 0;
    virtual std::string translateIntType(std::shared_ptr<IntType>) = 0;
    virtual std::string translateLongType(std::shared_ptr<LongType>) = 0;
    virtual std::string translateFloatType(std::shared_ptr<FloatType>) = 0;
    virtual std::string translateDoubleType(std::shared_ptr<DoubleType>) = 0;
    virtual std::string translateUnitType(std::shared_ptr<UnitType>) = 0;
    virtual std::string translateBooleanType(std::shared_ptr<BooleanType>) = 0;
    virtual std::string translateNothingType(std::shared_ptr<NothingType>) = 0;
    virtual std::string translateTuple2Type(
        std::shared_ptr<Tuple2Type> tuple2Type) = 0;
    virtual std::string translateTuple3Type(
        std::shared_ptr<Tuple3Type> tuple3Type) = 0;
    virtual std::string translateFuncType(
        std::shared_ptr<FuncType> funcType) = 0;

    virtual std::string translateDef(std::shared_ptr<Def> def) = 0;
    virtual std::string translateParam(std::shared_ptr<Param> param) = 0;
    virtual std::string translateIdentifier(
        std::shared_ptr<Identifier> identifier) = 0;

    virtual std::string translateIntLiteral(
        std::shared_ptr<IntLiteral> intLiteral) = 0;
    virtual std::string translateLongLiteral(
        std::shared_ptr<LongLiteral> longLiteral) = 0;
    virtual std::string translateFloatLiteral(
        std::shared_ptr<FloatLiteral> floatLiteral) = 0;
    virtual std::string translateDoubleLiteral(
        std::shared_ptr<DoubleLiteral>) = 0;
    virtual std::string translateBooleanLiteral(
        std::shared_ptr<BooleanLiteral>) = 0;
    virtual std::string translateUnitLiteral(std::shared_ptr<UnitLiteral>) = 0;
    virtual std::string translateTuple2Literal(
        std::shared_ptr<Tuple2Literal>) = 0;
    virtual std::string translateTuple3Literal(
        std::shared_ptr<Tuple3Literal>) = 0;

    virtual std::string translateExpr(std::shared_ptr<Expr> expr) = 0;
    virtual std::string translateOperator(std::shared_ptr<Operator> op) = 0;
    virtual std::string translateBinaryExpr(
        std::shared_ptr<BinaryExpr> binaryExpr) = 0;
    virtual std::string translateRef(std::shared_ptr<Ref> ref) = 0;
    virtual std::string translateNothing(std::shared_ptr<Nothing> nothing) = 0;
    virtual std::string translateLambda(std::shared_ptr<Lambda> lambda) = 0;
    virtual std::string translateBlock(std::shared_ptr<Block> block) = 0;
    virtual std::string translateBlockStmt(
        std::shared_ptr<BlockStmt> blockStmt) = 0;
    virtual std::string translateCall(std::shared_ptr<Call> call) = 0;
    virtual std::string translateAssignment(
        std::shared_ptr<Assignment> assignment) = 0;
    virtual std::string translateIfExpr(std::shared_ptr<IfExpr> ifExpr) = 0;
};
