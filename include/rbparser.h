#ifndef RBPARSER_H
#define RBPARSER_H

#include <string>
#include <memory>
#include <unordered_map>

#include <rbinstruction.h>

class RBParser {
    public:
        RBParser(const std::string& filePath);

        // only get back parsed instructions
        // if not yet loaded or validated, return nullptr
        std::shared_ptr<registerbased::Instructions> getInstructions();
        std::unordered_map<std::string, size_t> getLabels();
        
        void dumpInstructionsAndLabels();

    private:
        void loadAndValidateInstructions();

    private:
        std::shared_ptr<registerbased::Instructions> _instructions = nullptr;
        std::unordered_map<std::string, size_t> _labels;
        std::string _filePath;
};

#endif // RBPARSER_H