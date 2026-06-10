#include "parser.hpp"

#include <cctype>
#include <stdexcept>

namespace spider {

std::vector<std::string> Parser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;
    char quote = '\0';
    bool escaped = false;
    bool tokenStarted = false;

    auto flush = [&] {
        if (tokenStarted) {
            tokens.push_back(current);
            current.clear();
            tokenStarted = false;
        }
    };

    for (std::size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (escaped) {
            current += c;
            tokenStarted = true;
            escaped = false;
        } else if (c == '\\' && quote != '\'') {
            tokenStarted = true;
            if (quote == '"' && i + 1 < input.size() &&
                input[i + 1] != '"' && input[i + 1] != '\\' &&
                input[i + 1] != '$' && input[i + 1] != '`' && input[i + 1] != '\n') {
                current += '\\';
            } else {
                escaped = true;
            }
        } else if (quote != '\0') {
            if (c == quote) quote = '\0';
            else {
                current += c;
                tokenStarted = true;
            }
        } else if (c == '\'' || c == '"') {
            tokenStarted = true;
            quote = c;
        } else if (std::isspace(static_cast<unsigned char>(c))) {
            flush();
        } else if (c == '>' || c == '<' || c == '|' || c == '&') {
            flush();
            if (c == '>' && i + 1 < input.size() && input[i + 1] == '>') {
                tokens.emplace_back(">>");
                ++i;
            } else {
                tokens.emplace_back(1, c);
            }
        } else {
            current += c;
            tokenStarted = true;
        }
    }
    if (escaped) {
        current += '\\';
        tokenStarted = true;
    }
    if (quote != '\0') throw std::runtime_error("unterminated quote");
    flush();
    return tokens;
}

Pipeline Parser::parse(const std::string& input) {
    auto tokens = tokenize(input);
    Pipeline pipeline;
    pipeline.source = input;
    pipeline.commands.emplace_back();

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const auto& token = tokens[i];
        if (token == "|") {
            if (pipeline.commands.back().args.empty()) throw std::runtime_error("empty command near pipe");
            pipeline.commands.emplace_back();
        } else if (token == "<" || token == ">" || token == ">>") {
            if (++i >= tokens.size()) throw std::runtime_error("missing redirection target");
            Redirection::Type type = token == "<" ? Redirection::Type::Input :
                                     token == ">" ? Redirection::Type::Output :
                                                    Redirection::Type::Append;
            pipeline.commands.back().redirections.push_back({type, tokens[i]});
        } else if (token == "&") {
            if (i != tokens.size() - 1) throw std::runtime_error("'&' must appear at the end");
            pipeline.background = true;
        } else {
            pipeline.commands.back().args.push_back(token);
        }
    }
    if (!tokens.empty() && pipeline.commands.back().args.empty()) throw std::runtime_error("empty command");
    return pipeline;
}

}  // namespace spider
