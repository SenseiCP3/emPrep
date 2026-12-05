#ifndef STACKBASEDINTERPRETER_H
#define STACKBASEDINTERPRETER_H

#include <assemblyinterpreter.h>
#include <instructions.h>

#include <stack>

class StackbasedInterpreter : public AssemblyInterpreter<StackBased::Instruction> {
    public:
        StackbasedInterpreter(const std::string& filePath) : AssemblyInterpreter(filePath) {}
        virtual ~StackbasedInterpreter() = default;

        void run() override;
        void dumpInstructionsAndLabels() override;

    protected:
        std::optional<std::variant<StackBased::Instruction, Label>> parseLine(const std::string& line) const override;

    private:
        // for simplicity, support integer stack for now.
        std::stack<int> stack_;
        // TODO...
        // need PUSH 33, PUSH_DOUBLE 3.14, PUSH_STRING "blah", more explicit
        // std::stack<std::variant<int, double, std::string>> stack_;
};

#endif // STACKBASEDINTERPRETER_H