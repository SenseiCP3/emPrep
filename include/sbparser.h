#ifndef SBPARSER_H
#define SBPARSER_H

#include <string>
#include <memory>
#include <unordered_map>

#include <instructions.h>

class SBParser {
    public:
        SBParser(const std::string& filePath);

        // only get back parsed instructions
        // if not yet loaded or validated, return nullptr
        std::shared_ptr<StackBased::Instructions> getInstructions();
        std::unordered_map<std::string, size_t> getLabels();
        
        void dumpInstructionsAndLabels();

    private:
        void loadAndValidateInstructions();

    private:
        std::shared_ptr<StackBased::Instructions> _instructions = nullptr;
        std::unordered_map<std::string, size_t> _labels;
        std::string _filePath;
};

#endif // SBPARSER_H