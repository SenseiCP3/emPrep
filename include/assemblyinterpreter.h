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

        const std::vector<InstructionType>& getInstructions() const {
            loadAndValidateInstructionsIfNeeded();
            return instructions_;
        }
        const std::unordered_map<std::string, size_t>& getLabels() const {
            loadAndValidateInstructionsIfNeeded();
            return labelsToAddress_;
        }
    protected:
        virtual std::optional<std::variant<InstructionType, Label>> parseLine(const std::string& line) const = 0;

    private:
        void loadAndValidateInstructionsIfNeeded() const {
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
                    continue; // blank line
                }
                if (std::get_if<InstructionType>(&parsed.value())) {
                    const auto& instruct = std::get<InstructionType>(parsed.value());
                    instructions_.push_back(instruct);
                } else {
                    const auto& label = std::get<Label>(parsed.value());
                    labelsToAddress_[label.name] = instructions_.size();
                }
            }
            loaded_ = true;
        }

    protected:
        std::string filePath_;
        mutable std::vector<InstructionType> instructions_;
        mutable std::unordered_map<std::string, size_t> labelsToAddress_;
        mutable bool loaded_ = false;
};


#endif // ASSEMBLYINTERPRETER_H