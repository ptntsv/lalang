#pragma once

#include <memory>

#include "exprNode.hpp"
#include "refNode.hpp"
#include "tools/exceptions.hpp"

class Call : public Expr, public std::enable_shared_from_this<Call> {
public:
    std::shared_ptr<Expr> fun;
    std::vector<std::shared_ptr<Expr>> args;
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        std::shared_ptr<std::vector<std::shared_ptr<Param>>> params{nullptr};
        std::shared_ptr<Type> return_type{};
        if (auto ref = std::dynamic_pointer_cast<Ref>(fun)) {
            if (ref->tok.attribute == "first" ||
                ref->tok.attribute == "second" ||
                ref->tok.attribute == "third") {
                if (args.size() != 1) {
                    throw AccurateException(
                        scope->file_name,
                        "wrong number of arguments: expected 1, got " +
                            std::to_string(args.size()),
                        ref->tok.line, ref->tok.column);
                }
                auto arg_type = args[0]->visit(scope);
                if (auto tuple2 =
                        std::dynamic_pointer_cast<Tuple2Type>(arg_type)) {
                    if (ref->tok.attribute == "first") return tuple2->first;
                    if (ref->tok.attribute == "second") return tuple2->second;
                }
                if (auto tuple3 =
                        std::dynamic_pointer_cast<Tuple3Type>(arg_type)) {
                    if (ref->tok.attribute == "first") return tuple3->first;
                    if (ref->tok.attribute == "second") return tuple3->second;
                    if (ref->tok.attribute == "third") return tuple3->third;
                }
                throw AccurateException(
                    scope->file_name,
                    "type mismatch: expected tuple2 or tuple3, got " +
                        arg_type->to_string(),
                    ref->tok.line, ref->tok.column);
            }
        }
        auto fun_type = std::dynamic_pointer_cast<FuncType>(fun->visit(scope));
        if (!fun_type) {
            throw AccurateException(scope->file_name,
                                    "type mismatch: expected func type, got " +
                                        fun_type->to_string(),
                                    0, 0);
        }
        auto expected_types = fun_type->flatten();
        if (expected_types.size() != args.size()) {
            throw AccurateException(scope->file_name,
                                    "wrong number of arguments: expected " +
                                        std::to_string(expected_types.size()) +
                                        ", got " + std::to_string(args.size()),
                                    0, 0);
        }
        for (size_t i = 0; i < expected_types.size(); i++) {
            auto expected = expected_types.at(i);
            auto actual = args.at(i)->visit(scope);
            if (*expected != actual) {
                throw AccurateException(scope->file_name,
                                        "type mismatch, expected " +
                                            expected->to_string() + " got " +
                                            actual->to_string(),
                                        0, 0);
            }
        }
        return fun_type->range;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateCall(shared_from_this());
    }
    Call(std::shared_ptr<Expr> fun, std::vector<std::shared_ptr<Expr>> args)
        : Expr(fun->start, -1, "call", {fun}), fun(fun), args(args) {
        if (args.size() > 0) {
            end = args.at(args.size() - 1)->end + 1;
            subtrees.insert(subtrees.end(), args.begin(), args.end());
        } else {
            this->args.push_back(std::make_shared<Nothing>());
        }
    }
};
