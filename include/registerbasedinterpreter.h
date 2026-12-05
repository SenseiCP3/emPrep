#include <assemblyinterpreter.h>
#include <instructions.h>

#include <optional>
#include <variant>

class RegisterBasedInterpreter : public AssemblyInterpreter<RegisterBased::Instruction> {
    public:
        RegisterBasedInterpreter(const std::string& filePath) : AssemblyInterpreter(filePath) {}
        virtual ~RegisterBasedInterpreter() = default;

        void run() override;
        void dumpInstructionsAndLabels() override;

    protected:
        std::optional<std::variant<RegisterBased::Instruction, Label>> parseLine(const std::string& line) override;
};