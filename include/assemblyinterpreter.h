#ifndef ASSEMBLYINTERPRETER_H
#define ASSEMBLYINTERPRETER_H

#include <instructions.h>
#include <util.h>

#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <variant>

// pure interface.
template <typename InstructionType>
class AssemblyInterpreter {
    public:
        AssemblyInterpreter(const std::string& filePath) : filePath_(filePath) {}
        virtual ~AssemblyInterpreter() = default;
        virtual void run() = 0;
        virtual void dumpInstructionsAndLabels() = 0;

    protected:
        virtual std::optional<std::variant<InstructionType, Label>> parseLine(const std::string& line) = 0;

    private:
        const std::vector<InstructionType>& getInstructions() const {
            loadAndValidateInstructionsIfNeeded();
            return instructions_;
        }
        const std::unordered_map<std::string, size_t>& getLabels() const {
            loadAndValidateInstructionsIfNeeded();
            return labelsToAddress_;
        }

        void loadAndValidateInstructionsIfNeeded() {
            if (loaded_) {
                return;
            }

            instructions_.clear();
            labelsToAddress_.clear();

            std::istringstream stream{Util::readFile(filePath_)};
            std::string line;

            while (std::getline(stream, line)) {
                auto parsed = parseLine(line);
                if (!parsed) {
                    continue;
                }
                if (const auto* instruction = std::get_if<InstructionType>(&*parsed)) {
                    instructions_.push_back(*instruction);
                } else {
                    const auto& label = std::get<Label>(*parsed);
                    labelsToAddress_[label.name] = instructions_.size();
                }
            }
            loaded_ = true;
        }

    protected:
        std::string filePath_;
        std::vector<InstructionType> instructions_;
        std::unordered_map<std::string, size_t> labelsToAddress_;
        bool loaded_ = false;
};


#endif // ASSEMBLYINTERPRETER_H