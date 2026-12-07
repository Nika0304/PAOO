#pragma once

#include <string>

// namespace IMBRICAT (scriere C++17): biblioteca::util
// grupeaza functii ajutatoare, separat de clasele principale
namespace biblioteca::util {

void titluSectiune(const std::string& text);   // afiseaza un titlu de sectiune
std::string formatPret(double lei);            // 12.5 -> "12.50 lei"

} // namespace biblioteca::util
