#pragma once

#include <memory>

#include "astNode.hpp"
#include "lexer/lexer.hpp"
#include "tools/exceptions.hpp"

class Type : public AstNode {
public:
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        throw AccurateException(scope->file_name, "trying to visit type node",
                                0, 0);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return {};
    }
    virtual std::string to_string() = 0;
    virtual bool IsAssignableFrom(std::shared_ptr<Type> that) = 0;
    Type(size_t start, size_t end, const std::string& type, subtrees_t subtrees)
        : AstNode(start, end, type, subtrees) {
    }
    virtual bool operator==(std::shared_ptr<Type> that) = 0;
    virtual bool operator!=(std::shared_ptr<Type> that) {
        return !(*this == that);
    }
    Type() {
    }
};

class NumberType : public Type {
public:
    std::string to_string() override {
        return std::string{"number"};
    }
    NumberType(const Token& type, const std::string& str)
        : Type(type.start, type.start + type.attribute.length(), str, {}) {
    }
    NumberType() {
    }
};

class IntType : public NumberType,
                public std::enable_shared_from_this<IntType> {
public:
    std::string to_string() override {
        return std::string{"int"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateIntType(shared_from_this());
    }
    IntType(const Token& type)
        : NumberType(type, "simple_type." + IntType::to_string()) {
    }

    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<IntType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    IntType() {
    }
};

class LongType : public NumberType,
                 public std::enable_shared_from_this<LongType> {
public:
    std::string to_string() override {
        return std::string{"long"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateLongType(shared_from_this());
    }
    LongType(const Token& type)
        : NumberType(type, "simple_type." + to_string()) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<IntType>(that)) ||
               static_cast<bool>(std::dynamic_pointer_cast<LongType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    LongType() {
    }
};

class FloatType : public NumberType,
                  public std::enable_shared_from_this<FloatType> {
public:
    std::string to_string() override {
        return std::string{"float"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateFloatType(shared_from_this());
    }
    FloatType(const Token& type)
        : NumberType(type, "simple_type." + to_string()) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<FloatType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    FloatType() {
    }
};

class DoubleType : public NumberType,
                   public std::enable_shared_from_this<DoubleType> {
public:
    std::string to_string() override {
        return std::string{"double"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateDoubleType(shared_from_this());
    }
    DoubleType(const Token& type)
        : NumberType(type, "simple_type." + to_string()) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<IntType>(that)) ||
               static_cast<bool>(std::dynamic_pointer_cast<FloatType>(that)) ||
               static_cast<bool>(std::dynamic_pointer_cast<DoubleType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    DoubleType() {
    }
};

class BooleanType : public Type,
                    public std::enable_shared_from_this<BooleanType> {
public:
    std::string to_string() override {
        return std::string{"boolean"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateBooleanType(shared_from_this());
    }
    BooleanType(const Token& type)
        : Type(type.start, type.start + type.attribute.length(),
               "simple_type." + to_string(), {}) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<BooleanType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    BooleanType() {
    }
};

class UnitType : public Type, public std::enable_shared_from_this<UnitType> {
public:
    std::string to_string() override {
        return std::string{"unit"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateUnitType(shared_from_this());
    }
    UnitType(const Token& type)
        : Type(type.start, type.start + type.attribute.length(),
               "simple_type." + to_string(), {}) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<UnitType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    UnitType() {
    }
};

class NothingType : public Type,
                    public std::enable_shared_from_this<NothingType> {
public:
    std::string to_string() override {
        return std::string{"nothing"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateNothingType(shared_from_this());
    }
    NothingType(const Token& type)
        : Type(type.start, type.start + type.attribute.length(),
               "simple_type." + to_string(), {}) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        return static_cast<bool>(std::dynamic_pointer_cast<NothingType>(that));
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
    NothingType() {
    }
};

class Tuple2Type : public Type,
                   public std::enable_shared_from_this<Tuple2Type> {
public:
    std::shared_ptr<Type> first, second;
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateTuple2Type(shared_from_this());
    }
    std::string to_string() override {
        return std::string{"tuple2"};
    }
    Tuple2Type(std::shared_ptr<Type> first, std::shared_ptr<Type> second)
        : Type(first->start - 1, second->end + 1, "compose_type." + to_string(),
               {first, second}),
          first(first),
          second(second) {
    }
    Tuple2Type() = default;
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        auto tuple = std::dynamic_pointer_cast<Tuple2Type>(that);
        return tuple && first->IsAssignableFrom(tuple->first) &&
               second->IsAssignableFrom(tuple->second);
    }
    virtual bool operator==(std::shared_ptr<Type> that) override {
        return IsAssignableFrom(that) &&
               that->IsAssignableFrom(shared_from_this());
    }
};

class Tuple3Type : public Type,
                   public std::enable_shared_from_this<Tuple3Type> {
public:
    std::shared_ptr<Type> first, second, third;
    std::string to_string() override {
        return std::string{"tuple3"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateTuple3Type(shared_from_this());
    }
    Tuple3Type(std::shared_ptr<Type> first, std::shared_ptr<Type> second,
               std::shared_ptr<Type> third)
        : Type(first->start - 1, third->end + 1, "compose_type." + to_string(),
               {first, second, third}),
          first(first),
          second(second),
          third(third) {
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        auto tuple = std::dynamic_pointer_cast<Tuple3Type>(that);
        return tuple && first->IsAssignableFrom(tuple->first) &&
               second->IsAssignableFrom(tuple->second) &&
               third->IsAssignableFrom(tuple->third);
    }
    bool operator==(std::shared_ptr<Type> that) override {
        auto tuple = std::dynamic_pointer_cast<Tuple3Type>(that);
        return tuple && *first == tuple->first &&
               *second == tuple->second && *third == tuple->third;
    }
};

class FuncType : public Type, public std::enable_shared_from_this<FuncType> {
private:
    void flattenHelper(std::vector<std::shared_ptr<Type>>& acc,
                       std::shared_ptr<Type> current) {
        if (auto tuple = std::dynamic_pointer_cast<Tuple2Type>(current)) {
            acc.push_back(tuple->first);
            flattenHelper(acc, tuple->second);
        } else {
            acc.push_back(current);
        }
    }

public:
    std::shared_ptr<Type> domain, range;
    std::vector<std::shared_ptr<Type>> flatten() {
        std::vector<std::shared_ptr<Type>> flat{};
        flattenHelper(flat, domain);
        return flat;
    }
    std::string to_string() override {
        return std::string{"fun"};
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateFuncType(shared_from_this());
    }
    bool IsAssignableFrom(std::shared_ptr<Type> that) override {
        auto f = std::dynamic_pointer_cast<FuncType>(that);
        return f && domain->IsAssignableFrom(f->domain) &&
               range->IsAssignableFrom(f->range);
    }
    bool operator==(std::shared_ptr<Type> that) override {
        auto f = std::dynamic_pointer_cast<FuncType>(that);
        return f && *domain == f->domain && *range == f->range;
    }
    FuncType(size_t start, size_t end, std::shared_ptr<Type> domain,
             std::shared_ptr<Type> range)
        : Type(start, end, "compose_type." + to_string(), {domain, range}),
          domain(domain),
          range(range) {
    }
};
