#ifndef SBINSTRUCTION_H
#define SBINSTRUCTION_H

#include <string>
#include <vector>

namespace sbinstruction {

// stack-based instruction set
enum class OpCode {
    PUSH, // 1 operand, push to stack
    ADD,  // 0 operand, pop 2 from stack, push result
    SUB,  // 0 operand, pop 2 from stack, push result
    MUL,  // 0 operand, pop 2 from stack, push result
    DIV,  // 0 operand, pop 2 from stack, push result
    PRINT, // 0 operand, pop 1 from stack, print it
    POP,  // 0 operand, pop 1 from stack
    DUP,  // 0 operand, duplicate top of stack
    JMP,  // 1 operand, jump to label
    JZ,   // 1 operand, jump to label if top of stack is zero
    HALT  // 0 operand, stop execution
};

// the operands can either be immediate (constants) or labels (for jumps)
enum class OperandType {
    IMMEDIATE,
    LABEL
};

struct Operand {
    OperandType type;
    std::string value; // value can be an immediate constant or a label name
                       // e.g. JMP loop, stores "loop"
                       // e.g. PUSH 42, stores "42"
};

struct Instruction {
    OpCode opCode;
    std::vector<Operand> operands; // for stack-based it's typucally empty or at most one operand (for PUSH, PRINT, JMP, JZ)
};

} // namespace sbinstruction

#endif // SBINSTRUCTION_H