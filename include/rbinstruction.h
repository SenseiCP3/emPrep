#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <vector>
#include <string>

/*
    Assembly Instruction Definitions
*/

namespace registerbased {

enum class OpCode {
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

enum OperandType {
    REGISTER,
    IMMEDIATE,  // constants
    LABEL
};

struct Operand {
    OperandType type;
    std::string value; // This could be name of register, a label, or an immediate value
                       // consider using std::variant to store different types of values
};

// a line can be an label or an instruction
struct Label {
    std::string name;
};

struct Instruction {
    OpCode opCode; // MOV, ADD, SUB
    std::vector<Operand> operands; // R1, R2      R1, <label>
};

// Index to the vector is the instruction address (program counter)
using Instructions = std::vector<Instruction>;

} // namespace registerbased

#endif