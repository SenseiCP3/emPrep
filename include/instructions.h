#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <string>
#include <vector>
#include <variant>

enum OperandType {
    IMMEDIATE,
    LABEL,
    REGISTER  // may or may not use it.
};

struct Operand {
    OperandType type;  // label, immediate (register if register based asm)
    std::string value; // whichever one store as string. 
};

// a line can be a label or an instruction
struct Label {
    std::string name;
};

namespace RegisterBased {
    enum OpCode {
        MOV,   // MOV R1, 123
        ADD,   // ADD R3, R1, R2  
        SUB,   // SUB R3, R1, R2
        MUL,   // MUL R3, R1, R2
        DIV,   // DIV R3, R1, R2
        PRINT, // PRINT R1
        JMP,   // unconditional jump -- JMP <label>
        JZ,    // jump if register is zero -- JZ R1, <label>
        HALT
    };

    // Reg based instruction line
    struct Instruction {
        OpCode opCode;
        std::vector<Operand> operands;
    };

    // Reg Based instructions page
    using Instructions = std::vector<Instruction>;
} // namespace RegisterBased

namespace StackBased {
    enum OpCode {
        PUSH, // 1 operand, push to stack
        ADD,  // 0 operand, pop 2 from stack, push result
        SUB,  // 0 operand, pop 2 from stack, push result
        MUL,  // 0 operand, pop 2 from stack, push result
        DIV,  // 0 operand, pop 2 from stack, push result
        PRINT,// 0 operand, pop 1 from stack, print it
        POP,  // 0 operand, pop 1 from stack
        DUP,  // 0 operand, duplicate top of stack
        SWAP, // 0 operands: exchange the top two stack values
        JMP,  // 1 operand, jump to label
        JZ,   // 1 operand, jump to label if top of stack is zero
        HALT  // 0 operand, stop execution
    };

    struct Instruction {
        OpCode opCode;
        // for stack based, probably empty or at most 1 operand
        std::vector<Operand> operands;
    };

    using Instructions = std::vector<Instruction>;
} // namespace StackBased

using GeneralInstructions = std::variant<
    RegisterBased::Instructions,
    StackBased::Instructions
>;

#endif // INSTRUCTIONS_H