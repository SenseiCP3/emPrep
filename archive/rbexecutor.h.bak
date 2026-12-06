#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <unordered_map>
#include <vector>
#include <string>
#include <variant>
#include <memory>

#include <instructions.h>

using ValueType = std::variant<int, double, std::string>;

class RBExecutor {
    private:
        // "register name", "value"
        //std::unordered_map<std::string, ValueType> registers;
        std::unordered_map<std::string, int> simpRegisters;
        // do simple way and support integer only?

    public:
        RBExecutor();
        ~RBExecutor() = default;

        void run(
            const RegisterBased::Instructions& instructions,
            const std::unordered_map<std::string, size_t>& labelsToAddress
        );
};

#endif