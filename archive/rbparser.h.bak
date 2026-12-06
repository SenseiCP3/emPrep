#ifndef RBPARSER_H
#define RBPARSER_H

#include <string>
#include <memory>
#include <unordered_map>

#include <instructions.h>

class RBParser {
    public:
        RBParser(const std::string& filePath);

        const RegisterBased::Instructions& getInstructions();
        const std::unordered_map<std::string, size_t>& getLabels();
        void dumpInstructionsAndLabels();

    private:
        void loadAndValidateInstructions();

    private:
        RegisterBased::Instructions instructions_;
        std::unordered_map<std::string, size_t> labelsToAddress_;
        std::string filePath_;
};

#endif // RBPARSER_H