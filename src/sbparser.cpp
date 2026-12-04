#include "sbparser.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <optional>
#include <variant>

using namespace stackbasedinstruction;

SBParser::SBParser(const std::string& filePath) : _filePath(filePath) {

}


std::shared_ptr<stackbasedinstruction::Instructions> SBParser::getInstructions() {
    if (!_instructions) {
        loadAndValidateInstructions();
    }
    return _instructions;
}

std::unordered_map<std::string, size_t> SBParser::getLabels() {
    return _labels;
}

void SBParser::dumpInstructionsAndLabels() {
/*
    struct Instruction {
        OpCode opCode;
        std::vector<Operand> operands; // for stack-based it's typucally empty or at most one operand (for PUSH, PRINT, JMP, JZ)
    };
    // Index to the vector is the instruction address (program counter)
    using Instructions = std::vector<Instruction>;
    PUSH, // 1 operand, push to stack
    ADD,  // 0 operand, pop 2 from stack, push result
    SUB,  // 0 operand, pop 2 from stack, push result
    MUL,  // 0 operand, pop 2 from stack, push result
    DIV,  // 0 operand, pop 2 from stack, push result
    PRINT, // 0 operand, pop 1 from stack, print it
    POP,  // 0 operand, pop 1 from stack
    DUP,  // 0 operand, duplicate top of stack
    SWAP,  // 0 operands: exchange the top two stack values
    JMP,  // 1 operand, jump to label
    JZ,   // 1 operand, jump to label if top of stack is zero
    HALT  // 0 operand, stop execution
*/
    if (!_instructions) {
        std::cout << "No instructions loaded." << std::endl;
        return;
    }
    for (auto inst : *_instructions) {
        std::cout << ((inst.opCode==OpCode::PUSH) ? "PUSH" :
                        (inst.opCode==OpCode::ADD) ? "ADD" :
                        (inst.opCode==OpCode::SUB) ? "SUB" :
                        (inst.opCode==OpCode::MUL) ? "MUL" :
                        (inst.opCode==OpCode::DIV) ? "DIV" :
                        (inst.opCode==OpCode::PRINT) ? "PRINT" :
                        (inst.opCode==OpCode::POP) ? "POP" :
                        (inst.opCode==OpCode::DUP) ? "DUP" :
                        (inst.opCode==OpCode::SWAP) ? "SWAP" :
                        (inst.opCode==OpCode::JMP) ? "JMP" :
                        (inst.opCode==OpCode::JZ) ? "JZ" :
                        (inst.opCode==OpCode::HALT) ? "HALT" : "UNKNOWN") << " ";
        for (auto operand : inst.operands)
        {
            std::cout << operand.value << " ";
        }
        std::cout << std::endl;
    }
    for (auto l : _labels) {
        std::cout << "Label: " << l.first << " at address: " << l.second << std::endl;
    }
}

namespace {
    std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filePath);
        }
        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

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
                }
            } else if (token == "JZ") {
                inst.opCode = OpCode::JZ;
                if (stream >> token) {
                    inst.operands.push_back({OperandType::LABEL, token});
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
    _instructions = std::make_shared<Instructions>(instructions);
}