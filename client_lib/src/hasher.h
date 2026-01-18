#pragma once

#include <string>

namespace hasher {
std::string HashSHA256(const std::string& source_str, const std::string& salt);

std::string MurmurHash(const std::string& source_str, const std::string& seed_str);
}  // namespace hasher
