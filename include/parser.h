#ifndef PARSER_H
#define PARSER_H

#include <unordered_map>
#include <vector>

#include <instructions.h>

class Parser {
    public:
        Parser(const std::string& filePath) : filePath_(filePath) { }
        virtual ~Parser() = default;
        virtual void dumpInstructionsAndLabels() = 0;
        virtual const GeneralInstructions& getInstructions() = 0;
        virtual const std::unordered_map<std::string, size_t>& getLabels() = 0;

    protected:
        virtual void loadAndValidateInstructions() = 0;

    protected:
        GeneralInstructions instructions_;
        std::unordered_map<std::string, size_t> labelsToAddress_;
        std::string filePath_;
};

#endif // PARSER_H