#include "sbexecutor.h"
#include <iostream>

using namespace StackBased;

SBExecutor::SBExecutor() { }

void SBExecutor::run(
    const StackBased::Instructions& instructions,
    const std::unordered_map<std::string, size_t>& labelsToAddress
)
{
    if (instructions.empty()) {
        std::cout << "No instructions to execute." << std::endl;
        return;
    }
    std::cout << "Running:" << std::endl;
    size_t programCounter = 0; // init PC
    bool halted = false; // last instruction to bailout
    while (!halted && programCounter < instructions.size()) {
        bool jumped = false;
        auto instruction = instructions[programCounter];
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
                    int jumpAddress = labelsToAddress.at(labelName);  // label to address
                    programCounter = jumpAddress;
                    jumped = true;
                }
                break;
            case OpCode::JZ:   // 1 operand, jump to label if top of stack is zero
                {
                    int topValue = stack_.top(); stack_.pop();
                    if (topValue == 0) {
                        auto labelName = instruction.operands[0].value;
                        int jumpAddress = labelsToAddress.at(labelName);  // label to address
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
            if (programCounter >= instructions.size()) {
                throw std::runtime_error("Jumped to an invalid instruction address: " + std::to_string(programCounter));
                break;
            }
        }
    }
}