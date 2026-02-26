#include <print>

#include "argparser.hpp"

int main(int argc, char* argv[]){
    argparser parser;

    parser.add_argument<int>("-j", "--jobs");
    parser.parse(argc, argv);

    std::println("Jobs: {}", parser.get<int>("jobs"));
}
