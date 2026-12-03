# emPrep
Interview prep for EM

## Simple assembly Parser, Interpreter/Executor
High level: Given an assemblly file as input, parse and validate the instructions.  If it's valid, persist the instructions, ane execute.

### Assumptions:
What data types do we allow in our operation?

## Parser Class
- Read file line-by-line, remote white spaces, etc
- Validate Syntax, opCode and oparands
- OpCode enums definitions
- outputs the instruction object

## Instruction Class
Persist storage for validated instruction sets for the entire program.

## Executor Class
Maintain state of program execution and program counter.  It would served as a mini-VM