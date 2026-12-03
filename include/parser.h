#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <memory>
#include <instruction.h>

class Parser {
    public:
        Parser(const std::string& filePath);

        // only get back parsed instructions
        // if not yet loaded or validated, return nullptr
        std::shared_ptr<Instructions> getInstructions();
        void dumpInstructions();

    private:
        void loadAndValidateInstructions();

    private:
        std::shared_ptr<Instructions> _instructions;
        std::string _filePath;
};

#endif // PARSER_H