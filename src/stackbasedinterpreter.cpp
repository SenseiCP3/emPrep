#include <stackbasedinterpreter.h>
#include <iostream>

using namespace StackBased;

void StackbasedInterpreter::dumpInstructionsAndLabels() {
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

std::optional<std::variant<Instruction, Label>> StackbasedInterpreter::parseLine(const std::string& line) const
{
    std::istringstream stream(line);
    std::string token;
    if (!(stream >> token)) {
        return std::nullopt; // blank line
    }

    if (token.back() == ':') { // it's a label
        std::string name = token.substr(0, token.size() - 1);
        return std::optional<Label>{Label{name}};
    } else { // it's an instruction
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
        return std::optional<Instruction>{inst};
    }
}

void StackbasedInterpreter::run() {
    if (instructions_.empty()) {
        std::cout << "No instructions to execute." << std::endl;
        return;
    }
    std::cout << "Running:" << std::endl;
    size_t programCounter = 0; // init PC
    bool halted = false; // last instruction to bailout
    while (!halted && programCounter < instructions_.size()) {
        bool jumped = false;
        auto instruction = instructions_[programCounter];
        switch (instruction.opCode) {
            case OpCode::PUSH: // 1 operand, push to stack
                {
                    int value = std::stoi(instruction.operands[0].value);
                    stack_.push(value);
                }
                break;
            case OpCode::ADD: // 0 operand, pop 2 from stack, push result
            case OpCode::SUB:
            case OpCode::MUL:
            case OpCode::DIV:
                {
                    int rightOperand = stack_.top(); stack_.pop();
                    int leftOperand = stack_.top(); stack_.pop();
                    int result = (instruction.opCode==OpCode::ADD) ? leftOperand + rightOperand :
                                 (instruction.opCode==OpCode::SUB) ? leftOperand - rightOperand :
                                 (instruction.opCode==OpCode::MUL) ? leftOperand * rightOperand :
                                 (instruction.opCode==OpCode::DIV) ? leftOperand / rightOperand : 0;
                    stack_.push(result);
                }
                break;
            case OpCode::PRINT: // 0 operand, pop 1 from stack, print it
                {
                    int value = stack_.top(); stack_.pop();
                    std::cout << value << std::endl;
                }
                break;
            case OpCode::POP:  // 0 operand, pop 1 from stack
                {
                    stack_.pop();
                }
                break;
            case OpCode::DUP:  // 0 operand, duplicate top of stack
                {
                    int value = stack_.top();
                    stack_.push(value);
                }
                break;
            case OpCode::SWAP:  // 0 operands: exchange the top two stack values
                {
                    int topValue = stack_.top(); stack_.pop();
                    int secondValue = stack_.top(); stack_.pop();
                    stack_.push(topValue);
                    stack_.push(secondValue);
                }
                break;
            case OpCode::JMP:  // 1 operand, jump to label
                {
                    auto labelName = instruction.operands[0].value;
                    int jumpAddress = labelsToAddress_.at(labelName);  // label to address
                    programCounter = jumpAddress;
                    jumped = true;
                }
                break;
            case OpCode::JZ:   // 1 operand, jump to label if top of stack is zero
                {
                    int topValue = stack_.top(); stack_.pop();
                    if (topValue == 0) {
                        auto labelName = instruction.operands[0].value;
                        int jumpAddress = labelsToAddress_.at(labelName);  // label to address
                        programCounter = jumpAddress;
                        jumped = true;
                    }
                }
                break;
            case OpCode::HALT:  // 0 operand, stop execution
                halted = true;
                break;
        }

        if (!jumped) {
            // only do next instruction if not jumped
            programCounter++;
        } else {
            if (programCounter >= instructions_.size()) {
                throw std::runtime_error("Jumped to an invalid instruction address: " + std::to_string(programCounter));
                break;
            }
        }
    }
}