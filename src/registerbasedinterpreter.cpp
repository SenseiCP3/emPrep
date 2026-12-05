#include <registerbasedinterpreter.h>

#include <algorithm>
#include <sstream>
#include <iostream>
#include <vector>

using namespace RegisterBased; // from instructions.h

void RegisterBasedInterpreter::dumpInstructionsAndLabels() {
    if (instructions_.empty()) {
        std::cout << "No instructions loaded." << std::endl;
        return;
    }

    std::cout << "Instructions: " << std::endl;
    int i=0;
    for (const auto& inst : instructions_) {
        std::cout << "  [" << i++ << "]: ";        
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
        for (const auto& operand : inst.operands) {
            std::cout << " " << operand.value;
        }
        std::cout << std::endl;
    }

    std::cout << "Labels: " << std::endl;
    for (auto l : labelsToAddress_) {
        std::cout << "  " << l.first << " at [" << l.second << "]" << std::endl;
    }
}

namespace {
    bool isOperandRegister(const std::string& token) {
        return token.size() > 0 && token[0] == 'R';
    }
    bool isOperandImmediate(const std::string& token) {
        return token.size() > 0 && std::isdigit(token[0]);
    }
    bool isOperandLabel(const std::string& token) {
        return !isOperandRegister(token) && !isOperandImmediate(token);
    }
    Operand makeOperand(const std::string& token) {
        if (isOperandRegister(token)) {
            return {OperandType::REGISTER, token};
        } else if (isOperandImmediate(token)) {
            return {OperandType::IMMEDIATE, token};
        } else if (isOperandLabel(token)) {
            return {OperandType::LABEL, token};
        } else {
            throw std::runtime_error("Invalid operand: " + token);
        }
    }
    bool isLabelLine(const std::vector<std::string>& tokens) {
        return (tokens.size() == 1 && tokens[0].back() == ':');
    }
};

std::optional<std::variant<RegisterBased::Instruction, Label>> RegisterBasedInterpreter::parseLine(const std::string& line) const {
    std::string sanitizedLine = line;
    std::replace(sanitizedLine.begin(), sanitizedLine.end(), ',', ' ');

    std::istringstream lineStream(sanitizedLine);
    std::vector<std::string> tokens;
    // check each line against opcode and operand rules
    std::string token;
    while (lineStream >> token) {
        tokens.push_back(token);
    }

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
         if (isLabelLine(tokens)) {  // e.g. "blahLabel:"
            std::string labelName = tokens[0].substr(0, tokens[0].size() - 1); // minus the ':'
            return std::optional<Label>(Label{labelName});
        }
        return std::nullopt; // invalid opcode
    }

    return std::optional<Instruction>(inst);
};

void RegisterBasedInterpreter::run() {
    if (instructions_.empty()) {
        std::cout << "No instructions to execute." << std::endl;
        return;
    }

    std::cout << "Running:" << std::endl;
    bool halted = false; // last instruction to bailout
    size_t programCounter = 0;
    while (!halted && programCounter < instructions_.size()) {
        auto& inst = instructions_[programCounter];
        bool jumped = false;
        // execute the instruction here
        switch (inst.opCode) {
            case OpCode::MOV:
                {
                    auto op0Type = inst.operands[0].type;
                    auto op1Type = inst.operands[1].type;
                    if (op0Type != OperandType::REGISTER) {
                        throw std::runtime_error("MOV destination operand must be a register");
                    }
                    if (op1Type != OperandType::REGISTER && op1Type != OperandType::IMMEDIATE) {
                        throw std::runtime_error("MOV source operand must be a register or immediate value");
                    }
                    int op1Val = (op1Type == OperandType::IMMEDIATE) ?
                                    atoi(inst.operands[1].value.c_str()) : registers_[inst.operands[1].value];
                    registers_[inst.operands[0].value] = op1Val;
                }
                break;
            case OpCode::ADD:
            case OpCode::SUB:
            case OpCode::MUL:
            case OpCode::DIV:
                {
                    // handle arithmetic instructions (ADD, SUB, MUL, DIV)
                    auto op0Type = inst.operands[0].type;
                    auto op1Type = inst.operands[1].type;
                    auto op2Type = inst.operands[2].type;
                    if (op0Type != OperandType::REGISTER) {
                        throw std::runtime_error("Arithmetic sink operand must be a register");
                    }
                    if (op1Type == OperandType::LABEL || op2Type == OperandType::LABEL) {
                        throw std::runtime_error("Arithmetic instruction with label operand");
                        break;
                    }
                    int op1Val = (op1Type == OperandType::IMMEDIATE) ?
                                    atoi(inst.operands[1].value.c_str()) : registers_[inst.operands[1].value];
                    int op2Val = (op2Type == OperandType::IMMEDIATE) ?
                                    atoi(inst.operands[2].value.c_str()) : registers_[inst.operands[2].value];
                    int result = (inst.opCode == OpCode::ADD) ? op1Val + op2Val :
                               (inst.opCode == OpCode::SUB) ? op1Val - op2Val :
                               (inst.opCode == OpCode::MUL) ? op1Val * op2Val :
                               (inst.opCode == OpCode::DIV) ? op1Val / op2Val : 0;
                    registers_[inst.operands[0].value] = result;
                }
                break;
            case OpCode::PRINT:
                {
                    auto operand1Type = inst.operands[0].type;
                    if (operand1Type == OperandType::IMMEDIATE) {
                        std::cout << inst.operands[0].value << std::endl;
                    } else if (operand1Type == OperandType::REGISTER) {
                        std::cout << registers_[inst.operands[0].value] << std::endl;
                    } else { // LABEL
                        // no-op
                    }
                }
                break;
            case OpCode::JMP:
                {
                    auto op0Type = inst.operands[0].type;
                    if (op0Type != OperandType::LABEL) {
                        throw std::runtime_error("JMP operand must be a label");
                    }
                    auto labelName = inst.operands[0].value;
                    programCounter = labelsToAddress_.at(labelName);
                    jumped = true;
                }
                break;
            case OpCode::JZ:
                {
                    auto op0Type = inst.operands[0].type;
                    auto op1Type = inst.operands[1].type;
                    if (op0Type != OperandType::REGISTER) {
                        throw std::runtime_error("JZ operand 0 must be a register");
                    }
                    if (op1Type != OperandType::LABEL) {
                        throw std::runtime_error("JZ operand 1 must be a label");
                    }
                    auto regName = inst.operands[0].value;
                    auto labelName = inst.operands[1].value;
                    // jump to the specified label if the register is zero
                    if (registers_[regName] == 0) {
                        programCounter = labelsToAddress_.at(labelName);
                        jumped = true;
                    }
                }
                break;
            case OpCode::HALT:
                halted = true;
                break;
        }
        if (!jumped) {
            programCounter++;
        } else {
            if (programCounter >= instructions_.size()) {
                throw std::runtime_error("Jumped to an invalid instruction address: " + std::to_string(programCounter));
                break;
            }
        }
    }
}