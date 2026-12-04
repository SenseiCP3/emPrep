#include <rbparser.h>

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstring>
#include <optional>
#include <vector>
#include <iostream>
#include <variant>

using namespace registerbased;

namespace {
    std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filePath);
        }
        std::string content((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
        return content;
    }
}

RBParser::RBParser(const std::string& filePath)
    : _filePath(filePath)
{

}

namespace {
    bool isRegister(const std::string& token) {
        return token.size() > 0 && token[0] == 'R';
    }
    bool isImmediate(const std::string& token) {
        return token.size() > 0 && std::isdigit(token[0]);
    }
    bool isLabel(const std::string& token) {
        return !isRegister(token) && !isImmediate(token);
    }
    Operand makeOperand(const std::string& token) {
        if (isRegister(token)) {
            return {OperandType::REGISTER, token};
        } else if (isImmediate(token)) {
            return {OperandType::IMMEDIATE, token};
        } else if (isLabel(token)) {
            return {OperandType::LABEL, token};
        } else {
            throw std::runtime_error("Invalid operand: " + token);
        }
    }

    using ParsedLine = std::variant<Instruction, Label>;
    std::optional<ParsedLine> processLine(const std::string& line) {
        // tokenize the line into individual tokens
        // examples:
        // MOV R1, 123
        // ADD R3, R1, R2  
        // SUB R3, R1, R2
        // MUL R3, R1, R2
        // DIV R3, R1, R2
        // PRINT R1
        // JMP <label>
        // JZ R1, <label>
        // HALT

        std::string sanitizedLine = line;
        std::replace(sanitizedLine.begin(), sanitizedLine.end(), ',', ' ');

        std::istringstream lineStream(sanitizedLine);
        std::vector<std::string> tokens;
        // check each line against opcode and operand rules
        std::string token;
        while (lineStream >> token) {
            tokens.push_back(token);
        }

        std::cout << "### Tokens: ";
        for (const auto& token : tokens) {
            std::cout << token << " ";
        }
        std::cout << std::endl;

        if (tokens.empty()) {
            return std::nullopt;
        }

        Instruction inst;
        if (tokens[0] == "MOV") {
            if (tokens.size() != 3) {
                return std::nullopt; // invalid number of operands for MOV
            }
            inst.opCode = OpCode::MOV;
            inst.operands.push_back(makeOperand(tokens[1])); // dest
            inst.operands.push_back(makeOperand(tokens[2])); // src
        } else if (tokens[0] == "ADD" ||
                   tokens[0] == "SUB" ||
                   tokens[0] == "MUL" ||
                   tokens[0] == "DIV") {
            if (tokens.size() != 4) {
                return std::nullopt; // invalid number of operands for ADD
            }
            inst.opCode = (tokens[0] == "ADD") ? OpCode::ADD :
                          (tokens[0] == "SUB") ? OpCode::SUB :
                          (tokens[0] == "MUL") ? OpCode::MUL :
                          (tokens[0] == "DIV") ? OpCode::DIV : OpCode::ADD;
            // destination operand
            inst.operands.push_back(makeOperand(tokens[1]));
            // source operands
            inst.operands.push_back(makeOperand(tokens[2]));
            inst.operands.push_back(makeOperand(tokens[3]));
        } else if (tokens[0] == "PRINT") {
            if (tokens.size() != 2) {
                return std::nullopt; // invalid number of operands for PRINT
            }
            inst.opCode = OpCode::PRINT;
            inst.operands.push_back(makeOperand(tokens[1]));
        } else if (tokens[0] == "JMP") {
            if (tokens.size() != 2) {
                return std::nullopt; // invalid number of operands for JMP
            }
            inst.opCode = OpCode::JMP;
            inst.operands.push_back(makeOperand(tokens[1]));  // label operand
        } else if (tokens[0] == "JZ") {
            if (tokens.size() != 3) {
                return std::nullopt; // invalid number of operands for JZ
            }
            inst.opCode = OpCode::JZ;
            inst.operands.push_back(makeOperand(tokens[1]));  // register operand
            inst.operands.push_back(makeOperand(tokens[2]));  // label operand
        } else if (tokens[0] == "HALT") {
            inst.opCode = OpCode::HALT;
        } else {
            // if it's a label, store it in the _labels map
            if (tokens.size() == 1 && tokens[0].back() == ':') {
                std::string label = tokens[0].substr(0, tokens[0].size() - 1);
                return std::optional<ParsedLine>(Label{label});
            }
            // otherwise, it's an invalid opcode
            return std::nullopt; // invalid opcode
        }

        return std::optional<ParsedLine>(inst);
    }
}

void RBParser::loadAndValidateInstructions() {
    std::string content = readFile(_filePath);
    std::istringstream stream(content);
    std::string line;
    Instructions instructions;
    while (std::getline(stream, line)) {
        auto parsed = processLine(line);
        if (!parsed) {
            continue; // blank line
        }
        if (auto inst = std::get_if<Instruction>(&parsed.value())) {
            instructions.push_back(*inst);
        } else {
            // it's a label, store it in the _labels map
            auto label = std::get<Label>(parsed.value());
            // whatever the current size is, should be address of the next instruction
            _labels[label.name] = instructions.size();
        }
    }
    // if we get here, all lines were valid
    _instructions = std::make_shared<Instructions>(instructions);
}

std::shared_ptr<Instructions> RBParser::getInstructions() {
    if (!_instructions) {
        loadAndValidateInstructions();
    }
    return _instructions;
}

std::unordered_map<std::string, size_t> RBParser::getLabels() {
    if (!_instructions) {
        loadAndValidateInstructions();
    }
    return _labels;
}

void RBParser::dumpInstructionsAndLabels() {
    if (!_instructions) {
        std::cout << "No instructions loaded." << std::endl;
        return;
    }

    for (const auto& inst : *_instructions) {
        std::cout << "OpCode: ";
        switch (inst.opCode) {
            case OpCode::MOV: std::cout << "MOV"; break;
            case OpCode::ADD: std::cout << "ADD"; break;
            case OpCode::SUB: std::cout << "SUB"; break;
            case OpCode::MUL: std::cout << "MUL"; break;
            case OpCode::DIV: std::cout << "DIV"; break;
            case OpCode::PRINT: std::cout << "PRINT"; break;
            case OpCode::JMP: std::cout << "JMP"; break;
            case OpCode::JZ: std::cout << "JZ"; break;
            case OpCode::HALT: std::cout << "HALT"; break;
        }
        std::cout << " Operands: ";
        for (const auto& operand : inst.operands) {
            std::cout << operand.value << " ";
        }
        std::cout << std::endl;
    }
    for (auto l : _labels) {
        std::cout << "Label: " << l.first << " at address: " << l.second << std::endl;
    }
}