#include "parser/nodes/astNode.hpp"

std::pair<std::shared_ptr<AstNode>, bool> ScopeNode::insert(
    const std::pair<std::string, std::shared_ptr<AstNode>>& pair) {
    auto [it, inserted] = main_table_.insert(pair);
    return std::make_pair(it->second, inserted);
}

auto Scope::populate(const Token& tok, std::shared_ptr<AstNode> node)
    -> std::pair<std::shared_ptr<AstNode>, bool> {
    auto id = tok.attribute;
    auto& current_scope = scopes.front();
    return current_scope.insert({id, node});
}
auto Scope::populate(const std::string& attr, std::shared_ptr<AstNode> node)
    -> std::pair<std::shared_ptr<AstNode>, bool> {
    auto& current_scope = scopes.front();
    return current_scope.insert({attr, node});
}
void Scope::createScope() {
    scopes.push_front(ScopeNode());
}
void Scope::removeScope() {
    if (scopes.size() < 2) {
        std::cout << "Can't remove global scope" << std::endl;
        return;
    }
    scopes.pop_front();
}
auto Scope::find(const std::string& id) -> std::shared_ptr<AstNode> {
    std::shared_ptr<AstNode> needle{nullptr};
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
        auto node = scope->main_table_.find(id);
        if (node != scope->main_table_.end()) needle = node->second;
    }
    return needle;
}
