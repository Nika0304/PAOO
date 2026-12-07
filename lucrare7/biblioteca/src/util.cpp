#include <iostream>
#include <sstream>
#include <iomanip>
#include <biblioteca/util.hpp>

namespace biblioteca::util {

void titluSectiune(const std::string& text) {
    std::cout << "\n " << text << " \n";
}

std::string formatPret(double lei) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << lei << " lei";
    return out.str();
}

} // namespace biblioteca::util
