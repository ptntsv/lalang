#include <fstream>
#include <iostream>

#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "tools/exceptions.hpp"

std::shared_ptr<AstTree> parse(const std::string& file) {
    std::filesystem::path srcPath{file};
    Scanner scanner{srcPath};
    auto tokens = scanner.scan();
    Parser parser{tokens, srcPath.filename()};
    return parser.parse();
}

void parsing(std::shared_ptr<AstTree> ast, const std::string& dst) {
    std::filesystem::path jsonPath{dst};
    std::ofstream output{jsonPath};
    output << ast->serialize().dump(2);
}

int main(int argc, char* argv[]) {
    try {
        auto ast = parse(argv[2]);
        std::string arg{argv[1]};
        if (arg == "parsing")
            parsing(ast, argv[3]);
        else if (arg == "semantic-analysis") {
            ast->visit();
        } else if (arg == "translation") {
            ast->visit();
            ast->translateToCpp(argv[3]);
        }
    } catch (GeneralException& ex) {
        std::cerr << std::string(ex) << std::endl;
        return 1;
    }
    return 0;
}
