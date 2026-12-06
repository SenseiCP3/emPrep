# emPrep
Interview prep for EM

## Simple assembly Parser, Interpreter/Executor
High level: Given an assemblly file as input, parse and validate the instructions.  If it's valid, persist the instructions, ane execute.

### Assumptions:
What data types do we allow in our operation?

## Instruction Class
- Persist storage for validated instruction sets, labels.

## Interpreter parser
- Read file line-by-line, it can be either an instruction, a label, or a blank line.
- Validate Syntax, opCode and oparands
- OpCode enums definitions
- Dump the instruction object

## Interpreter run()
- Maintain state of program execution and program counter.

### Build and run:
```
  ./buildme.sh
```
### Run register-based assembly files
```
  ./emPrepExec -r examples/testregisterbased1.asm
  ./emPrepExec -r examples/testregisterbased2.asm 
```
### Run stack-based assembly files
```
  ./emPrepExec -s examples/teststackbased1.asm
  ./emPrepExec -s examples/teststackbased2.asm
```

## GDB -- add .vscode/launch.json
```
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "GDB Launch",
            "type": "cppdbg",
            "request": "launch",
            "program": "/workspaces/emPrep/emPrepExec",
            "args": [],
            "stopAtEntry": false,
            "cwd": "/workspaces/emPrep/",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "miDebuggerPath": "/usr/bin/gdb",
            "setupCommands": [
                {
                    "description": "Enable pretty-printing for gdb",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ]
        }
    ]
}
```
