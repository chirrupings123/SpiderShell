#include "parser.hpp"

#include <cassert>
#include <iostream>

int main() {
    using spider::Parser;
    auto quoted = Parser::parse(R"(echo "Friendly Neighborhood Spider-Man" 'Miles Morales')");
    assert(quoted.commands.size() == 1);
    assert(quoted.commands[0].args.size() == 3);
    assert(quoted.commands[0].args[1] == "Friendly Neighborhood Spider-Man");
    assert(quoted.commands[0].args[2] == "Miles Morales");

    auto empty = Parser::parse(R"(printf "<%s>" "" '')");
    assert(empty.commands[0].args.size() == 4);
    assert(empty.commands[0].args[2].empty());
    assert(empty.commands[0].args[3].empty());

    auto quotedEscape = Parser::parse(R"(echo "line\n")");
    assert(quotedEscape.commands[0].args[1] == R"(line\n)");

    auto escaped = Parser::parse(R"(echo one\ two \"web\")");
    assert(escaped.commands[0].args[1] == "one two");
    assert(escaped.commands[0].args[2] == "\"web\"");

    auto pipeline = Parser::parse("cat < input.txt | sort | uniq >> output.txt &");
    assert(pipeline.commands.size() == 3);
    assert(pipeline.background);
    assert(pipeline.commands[0].redirections[0].type == spider::Redirection::Type::Input);
    assert(pipeline.commands[2].redirections[0].type == spider::Redirection::Type::Append);

    bool threw = false;
    try { Parser::parse("echo 'unfinished"); } catch (...) { threw = true; }
    assert(threw);

    std::cout << "parser tests passed\n";
}
