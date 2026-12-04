#include <rbexecutor.h>
#include <iostream>

using namespace RegisterBased;

RBExecutor::RBExecutor(
    //const std::shared_ptr<Instructions>& instructions,
    //const std::unordered_map<std::string, size_t>& labels
) //: _instructions(instructions),
  //  _labels(labels)
{

}

void RBExecutor::run(
    const Instructions& instructions,
    const std::unordered_map<std::string, size_t>& labelsToAddress
) {
    if (instructions.empty()) {
        std::cout << "No instructions to execute." << std::endl;
        return;
    }

    bool halted = false; // last instruction to bailout
    size_t programCounter = 0;
    while (!halted && programCounter < instructions.size()) {
        auto& inst = instructions[programCounter];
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
                                    atoi(inst.operands[1].value.c_str()) : simpRegisters[inst.operands[1].value];
                    simpRegisters[inst.operands[0].value] = op1Val;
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
                                    atoi(inst.operands[1].value.c_str()) : simpRegisters[inst.operands[1].value];
                    int op2Val = (op2Type == OperandType::IMMEDIATE) ?
                                    atoi(inst.operands[2].value.c_str()) : simpRegisters[inst.operands[2].value];
                    int result = (inst.opCode == OpCode::ADD) ? op1Val + op2Val :
                               (inst.opCode == OpCode::SUB) ? op1Val - op2Val :
                               (inst.opCode == OpCode::MUL) ? op1Val * op2Val :
                               (inst.opCode == OpCode::DIV) ? op1Val / op2Val : 0;
                    simpRegisters[inst.operands[0].value] = result;
                }
                break;
            case OpCode::PRINT:
                {
                    auto operand1Type = inst.operands[0].type;
                    if (operand1Type == OperandType::IMMEDIATE) {
                        std::cout << inst.operands[0].value << std::endl;
                    } else if (operand1Type == OperandType::REGISTER) {
                        std::cout << simpRegisters[inst.operands[0].value] << std::endl;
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
                    // per label's value, set next pc
                    programCounter = labelsToAddress.at(labelName);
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
                    if (simpRegisters[regName] == 0) {
                        // per label's value, set next pc
                        programCounter = labelsToAddress.at(labelName);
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
        }
    }
    
}