#ifndef SBEXECUTOR_H
#define SBEXECUTOR_H

#include <vector>
#include <string>
#include <stack>
#include <memory>
#include <unordered_map>

#include <instructions.h>

class SBExecutor {
    private:
        // for simplicity, support integer stack for now.
        std::stack<int> _stack;
        // TODO...
        // std::stack<std::variant<int, double, std::string>> _stack;

    public:
        SBExecutor();
        ~SBExecutor() = default;

        void run(
            const StackBased::Instructions& instructions,
            const std::unordered_map<std::string, size_t>& labelsToAddress
        );
};

#endif