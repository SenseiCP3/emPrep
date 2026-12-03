#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <unordered_map>
#include <vector>
#include <string>
#include <variant>
#include <memory>
#include <instruction.h>

using ValueType = std::variant<int, double, std::string>;

class Executor {
    private:
        // "register name", "value"
        std::unordered_map<std::string, ValueType> registers;
        std::unordered_map<std::string, int> simpRegisters;
        // do we simple way??? and support integer only?
        //std::vector<int> simpleRegs;

        unsigned int program_counter = 0;
        bool halted = false;
        std::shared_ptr<Instructions> _instructions;
        std::unordered_map<std::string, size_t> _labels;

    public:
        Executor(
            const std::shared_ptr<Instructions>& instructions,
            const std::unordered_map<std::string, size_t>& labels
        );
        ~Executor() = default;

        void run();
};

#endif