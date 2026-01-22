#include <string>
#include <vector>

class Lexer {
   public:
    Lexer(std::string &content);
    std::vector<std::string> process();

   private:
    std::string &content;
    std::vector<std::string> terms;

    int start;
    int currentPos;

    void scanNumber();
    void scanWord();

    char peek();
    char peekNext();
    bool isAtEOF();
    bool isNumber(const char &c);
    bool isAlphabet(const char &c);
};
