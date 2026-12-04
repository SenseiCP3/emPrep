#ifndef SBEXECUTOR_H
#define SBEXECUTOR_H

#include <vector>
#include <string>
#include <stack>
#include <sbinstruction.h>
#include <memory>
#include <unordered_map>

class SBExecutor {
    private:
        // for simplicity, support integer stack for now.
        std::stack<int> _stack;
        // TODO...
        // std::stack<std::variant<int, double, std::string>> _stack;
        std::shared_ptr<stackbasedinstruction::Instructions> _instructions;
        std::unordered_map<std::string, size_t> _labels;
        unsigned int program_counter = 0;
        bool halted = false;

    public:
        SBExecutor(
            const std::shared_ptr<stackbasedinstruction::Instructions>& instructions,
            const std::unordered_map<std::string, size_t>& labels
        );
        ~SBExecutor() = default;

        void run();
};

#endif