#include <util.h>

namespace Util {

std::string readFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filePath);
    }        
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

}