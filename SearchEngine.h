#include <string>
#include <unordered_map>
#include <vector>

#include "lib/pugixml/pugixml.hpp"

typedef std::unordered_map<std::string, double> TermFreq;

class SearchEngine {
   public:
    SearchEngine();

    void addDocument(const std::string &path);
    void addDir(const std::string &path);
    void compile();
    void find(std::string &keyword);

   private:
    std::vector<std::string> filePaths;
    std::unordered_map<std::string, TermFreq> allDocTermFreq;
    std::unordered_map<std::string, int> termInDocCount;

    void parseAndPersistToDatabase();
    std::string parseFile(const std::string &filePath);
    std::string collectText(const pugi::xml_node &node);

    TermFreq getTermFreq(std::string &content);
    double getTermInverseDocumentFreq(const std::string &term);
    double calculateTFIDF(const std::string &term, const std::string &path);

    void saveToDatabase();

    bool isAlphanumeric(const std::string &text) const;
};
