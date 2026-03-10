#pragma once
#include <filesystem>
#include <fstream>

#include "astNode.hpp"
#include "lexer/lexer.hpp"
#include "rootNode.hpp"
#include "tools/CppVisitor.hpp"
#include "tools/exceptions.hpp"
#include "typeNode.hpp"

void to_json(ordjson& j, std::shared_ptr<AstNode> n);

class AstTree : public Visitable {
    std::string src_file_name_;
    std::shared_ptr<Root> root_;
    std::shared_ptr<Scope> global_scope_;
    TranslationVisitor* visitor_;

public:
    std::shared_ptr<Type> visit(
        std::shared_ptr<Scope> scope = nullptr) override {
        global_scope_->createScope();
        add_predefined_functions(global_scope_);
        root_->visit(global_scope_);
        return std::make_shared<UnitType>();
    }
    void translateToCpp(const std::string& dst_file_name) {
        std::filesystem::path dstPath{dst_file_name};
        std::ofstream output{dstPath};
        find_entry_point();
        std::string program{};
        program.reserve(root_->end);
        program += add_includes();
        for (auto& sub : root_->subtrees) {
            program += sub->accept(visitor_) + "\n";
        }
        output << program;
    }
    std::string add_includes() {
        std::string includes =
            "#include <string>\n"
            "#include <functional>\n"
            "#include <tuple>\n";
        return includes;
    }
    void add_subtree(std::shared_ptr<AstNode> subtree) {
        root_->subtrees.push_back(subtree);
    }
    void add_predefined_functions(std::shared_ptr<Scope> global_scope) {
		// global_scope_->populate("first2", {});
		// global_scope_->populate("second2", {});
		//
		// global_scope_->populate("first3", {});
		// global_scope_->populate("second3", {});
		// global_scope_->populate("third3", {});
    }
    void find_entry_point() {
        if (auto main =
                std::dynamic_pointer_cast<Def>(global_scope_->find("main"))) {
            if (main->params.size() == 1 &&
                *main->params[0]->type == std::make_shared<IntType>() &&
                *main->retType == std::make_shared<IntType>()) {
                return;
            }
        }
        throw GeneralException(src_file_name_, "Entry point didn't found");
    }
    nlohmann::ordered_json serialize() {
        return ordjson{{"source", src_file_name_}, {"root", root_}};
    }
    AstTree(const std::string& src_file_name, std::shared_ptr<Root> root)
        : src_file_name_(src_file_name),
          root_(root),
          visitor_(new CppVisitor()),
          global_scope_(std::make_shared<Scope>(src_file_name_)) {
    }
    ~AstTree() {
        delete visitor_;
    }
};
