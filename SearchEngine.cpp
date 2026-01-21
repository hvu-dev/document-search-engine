#include "SearchEngine.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <print>

#include "Lexer.h"
#include "lib/pugixml/pugixml.hpp"

SearchEngine::SearchEngine() {
    this->filePaths = {};
    this->termInDocCount = {};
    this->allDocTermFreq = {};
}

void SearchEngine::compile() {
    if (this->filePaths.size() == 0) {
        std::print("No document to compile");
        return;
    }
    this->parseAndPersistToDatabase();
}

void SearchEngine::addDocument(const std::string &filePath) {
    this->filePaths.emplace_back(filePath);
}

void SearchEngine::addDir(const std::string &path) {
    std::filesystem::directory_iterator dirIter =
        std::filesystem::directory_iterator(path);
    for (const auto &filePath : dirIter) {
        this->filePaths.emplace_back(filePath.path().string());
    }
}

TermFreq SearchEngine::getTermFreq(std::string &content) {
    Lexer lexer(content);
    std::vector<std::string> terms = lexer.process();
    TermFreq result = {};
    result.reserve(int(terms.size() / 2));
    for (const std::string &term : terms) {
        if (result.find(term) == result.end())
            result[term] = 1;
        else
            result[term] += 1;
    }

    for (auto &[word, freq] : result) {
        freq /= terms.size();

        if (this->termInDocCount.find(word) == this->termInDocCount.end())
            this->termInDocCount[word] = 0;
        else
            this->termInDocCount[word]++;
    }

    return result;
}

double SearchEngine::getTermInverseDocumentFreq(const std::string &term) {
    int documentCount = 1;
    if (this->termInDocCount.find(term) != this->termInDocCount.end())
        documentCount = this->termInDocCount[term];

    return std::log(this->filePaths.size() / documentCount);
}

double SearchEngine::calculateTFIDF(
    const std::string &term, const std::string &path
) {
    return this->allDocTermFreq[path][term] *
           this->getTermInverseDocumentFreq(term);
}

void SearchEngine::parseAndPersistToDatabase() {
    for (const std::string &path : this->filePaths) {
        std::string content = this->parseFile(path);
        this->allDocTermFreq[path] = this->getTermFreq(content);
        this->saveToDatabase();
    }
}

void SearchEngine::saveToDatabase() {}

std::string SearchEngine::parseFile(const std::string &filePath) {
    pugi::xml_document doc;
    doc.load_file(filePath.data());
    return this->collectText(doc);
}

std::string SearchEngine::collectText(const pugi::xml_node &node) {
    std::string content = "";
    for (pugi::xml_node child : node.children()) {
        // node_pcdata is standard text; node_cdata is text inside <![CDATA[ ]]>
        if (child.type() == pugi::node_pcdata ||
            child.type() == pugi::node_cdata) {
            content += " ";
            content += child.value();
        }
        // Recurse into child elements
        content += collectText(child);
    }

    return content;
}

bool SearchEngine::isAlphanumeric(const std::string &text) const {
    return std::all_of(text.begin(), text.end(), [](char c) {
        return std::isalnum(c);
    });
}

void SearchEngine::find(std::string &keyword) {
    Lexer lexer(keyword);
    std::vector<std::string> terms = lexer.process();
    std::vector<std::pair<std::string, double>> ranking;
    for (auto &[path, termFreq] : this->allDocTermFreq) {
        double rankingScore = 0.0;
        for (const std::string &term : terms) {
            rankingScore += this->calculateTFIDF(term, path);
        }
        ranking.push_back({path, rankingScore});
    }
    std::sort(
        ranking.begin(),
        ranking.end(),
        [=](std::pair<std::string, double> &first,
            std::pair<std::string, double> &second) {
            return first.second > second.second;
        }
    );

    for (int i = 0; i < 10; i++) {
        std::println("{} -> {}", ranking[i].first, ranking[i].second);
    }
}
