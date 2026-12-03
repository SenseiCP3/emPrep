#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <memory>
#include <instruction.h>
#include <unordered_map>

class Parser {
    public:
        Parser(const std::string& filePath);

        // only get back parsed instructions
        // if not yet loaded or validated, return nullptr
        std::shared_ptr<Instructions> getInstructions();
        std::unordered_map<std::string, size_t> getLabels();
        
        void dumpInstructions();

    private:
        void loadAndValidateInstructions();

    private:
        std::shared_ptr<Instructions> _instructions = nullptr;
        std::unordered_map<std::string, size_t> _labels;
        std::string _filePath;
};

#endif // PARSER_H