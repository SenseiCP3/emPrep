#include "sbexecutor.h"
#include <iostream>

using namespace stackbasedinstruction;

SBExecutor::SBExecutor(
    const std::shared_ptr<stackbasedinstruction::Instructions>& instructions,
    const std::unordered_map<std::string, size_t>& labels
) : _instructions(instructions), _labels(labels) {

}

void SBExecutor::run() {

    if (!_instructions) {
        std::cout << "No instructions to execute." << std::endl;
        return;
    }
    program_counter = 0;

    auto instructions = *_instructions;
    bool jumped = false;
    while (!halted && program_counter < instructions.size()) {
        jumped = false;
        auto instruction = instructions[program_counter];
        switch (instruction.opCode) {
            case OpCode::PUSH: // 1 operand, push to stack
                {
                    int value = std::stoi(instruction.operands[0].value);
                    _stack.push(value);
                }
                break;
            case OpCode::ADD: // 0 operand, pop 2 from stack, push result
            case OpCode::SUB:
            case OpCode::MUL:
            case OpCode::DIV:
                {
                    int rightOperand = _stack.top(); _stack.pop();
                    int leftOperand = _stack.top(); _stack.pop();
                    int result = (instruction.opCode==OpCode::ADD) ? leftOperand + rightOperand :
                                 (instruction.opCode==OpCode::SUB) ? leftOperand - rightOperand :
                                 (instruction.opCode==OpCode::MUL) ? leftOperand * rightOperand :
                                 (instruction.opCode==OpCode::DIV) ? leftOperand / rightOperand : 0;
                    _stack.push(result);
                }
                break;
            case OpCode::PRINT: // 0 operand, pop 1 from stack, print it
                {
                    int value = _stack.top(); _stack.pop();
                    std::cout << value << std::endl;
                }
                break;
            case OpCode::POP:  // 0 operand, pop 1 from stack
                {
                    _stack.pop();
                }
                break;
            case OpCode::DUP:  // 0 operand, duplicate top of stack
                {
                    int value = _stack.top();
                    _stack.push(value);
                }
                break;
            case OpCode::SWAP:  // 0 operands: exchange the top two stack values
                {
                    int topValue = _stack.top(); _stack.pop();
                    int secondValue = _stack.top(); _stack.pop();
                    _stack.push(topValue);
                    _stack.push(secondValue);
                }
                break;
            case OpCode::JMP:  // 1 operand, jump to label
                {
                    auto labelName = instruction.operands[0].value;
                    int jumpAddress = _labels[labelName];  // label to address
                    program_counter = jumpAddress;
                    jumped = true;
                }
                break;
            case OpCode::JZ:   // 1 operand, jump to label if top of stack is zero
                {
                    int topValue = _stack.top(); _stack.pop();
                    if (topValue == 0) {
                        auto labelName = instruction.operands[0].value;
                        int jumpAddress = _labels[labelName];  // label to address
                        program_counter = jumpAddress;
                        jumped = true;
                    }
                }
                break;
            case OpCode::HALT:  // 0 operand, stop execution
                halted = true;
                break;
        }

        if (!jumped) {
            // only process next instruction if not jumped
            program_counter++;
        }
    }
}