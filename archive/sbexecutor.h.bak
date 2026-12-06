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
        std::stack<int> stack_;
        // TODO...
        // need PUSH 33, PUSH_DOUBLE 3.14, PUSH_STRING "blah", more explicit
        // std::stack<std::variant<int, double, std::string>> stack_;

    public:
        SBExecutor();
        ~SBExecutor() = default;

        void run(
            const StackBased::Instructions& instructions,
            const std::unordered_map<std::string, size_t>& labelsToAddress
        );
};

#endif