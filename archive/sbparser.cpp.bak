#include <sbparser.h>
#include <util.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <optional>
#include <variant>

using namespace StackBased;

SBParser::SBParser(const std::string& filePath) : filePath_(filePath) {

}

const StackBased::Instructions& SBParser::getInstructions() {
    if (instructions_.empty()) {
        loadAndValidateInstructions();
    }
    return instructions_;
}

const std::unordered_map<std::string, size_t>& SBParser::getLabels() {
    if (instructions_.empty()) {
        loadAndValidateInstructions();
    }
    return labelsToAddress_;
}

void SBParser::dumpInstructionsAndLabels() {
    if (instructions_.empty()) {
        std::cout << "No instructions loaded." << std::endl;
        return;
    }

    std::cout << "Instructions: " << std::endl;
    int i=0;    
    for (auto inst : instructions_) {
        std::cout << "  [" << i++ << "]: ";
        switch (inst.opCode) {
            case OpCode::PUSH: std::cout << "PUSH"; break;
            case OpCode::ADD: std::cout << "ADD"; break;
            case OpCode::SUB: std::cout << "SUB"; break;
            case OpCode::MUL: std::cout << "MUL"; break;
            case OpCode::DIV: std::cout << "DIV"; break;
            case OpCode::PRINT: std::cout << "PRINT"; break;
            case OpCode::POP: std::cout << "POP"; break;
            case OpCode::DUP: std::cout << "DUP"; break;
            case OpCode::SWAP: std::cout << "SWAP"; break;
            case OpCode::JMP: std::cout << "JMP"; break;
            case OpCode::JZ: std::cout << "JZ"; break;
            case OpCode::HALT: std::cout << "HALT"; break;
        }
        for (auto operand : inst.operands) {
            std::cout << " " << operand.value;
        }
        std::cout << std::endl;
    }

    std::cout << "Labels: " << std::endl;
    for (auto l : labelsToAddress_) {
        std::cout << "  " << l.first << " at [address: " << l.second << "]" << std::endl;
    }
}

namespace {
    using ParsedLine = std::variant<Instruction, Label>;
    std::optional<ParsedLine> processLine(const std::string& line) {
        std::istringstream stream(line);
        std::string token;
        if (!(stream >> token)) {
            return std::nullopt; // blank line
        }
        if (token.back() == ':') { // it's a label
            std::string name = token.substr(0, token.size() - 1);
            return std::optional<ParsedLine>{Label{name}};
        } else {
            // it's an instruction
            Instruction inst;
            if (token == "PUSH") {
                inst.opCode = OpCode::PUSH;
                if (stream >> token) {
                    inst.operands.push_back({OperandType::IMMEDIATE, token});
                } else {
                    throw std::runtime_error("PUSH instruction requires an operand.");
                }
            } else if (token == "ADD") {
                inst.opCode = OpCode::ADD;
                
            } else if (token == "SUB") {
                inst.opCode = OpCode::SUB;
            } else if (token == "MUL") {
                inst.opCode = OpCode::MUL;
            } else if (token == "DIV") {
                inst.opCode = OpCode::DIV;
            } else if (token == "PRINT") {
                inst.opCode = OpCode::PRINT;
            } else if (token == "POP") {
                inst.opCode = OpCode::POP;
            } else if (token == "DUP") {
                inst.opCode = OpCode::DUP;
            } else if (token == "SWAP") {
                inst.opCode = OpCode::SWAP;
            } else if (token == "JMP") {
                inst.opCode = OpCode::JMP;
                if (stream >> token) {
                    inst.operands.push_back({OperandType::LABEL, token});
                } else {
                    throw std::runtime_error("JMP instruction requires a label operand.");
                }
            } else if (token == "JZ") {
                inst.opCode = OpCode::JZ;
                if (stream >> token) {
                    inst.operands.push_back({OperandType::LABEL, token});
                } else {
                    throw std::runtime_error("JZ instruction requires a label operand.");
                }
            } else if (token == "HALT") {
                inst.opCode = OpCode::HALT;
            } else {
                throw std::runtime_error("Unknown instruction: " + token);
            }
            return std::optional<ParsedLine>{inst};
        }

    }

};

void SBParser::loadAndValidateInstructions() {
    std::string content = Util::readFile(filePath_);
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
            // it's a label, bookkeep in hash
            auto label = std::get<Label>(parsed.value());
            // whatever the current size is, should be address of the next instruction
            labelsToAddress_[label.name] = instructions.size();
        }
    }
    instructions_ = instructions;
}