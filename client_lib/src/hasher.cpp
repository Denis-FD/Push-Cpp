#include "hasher.h"

#include <iomanip>
#include <openssl/sha.h>
#include <span>
#include <sstream>

#include "MurmurHash3.h"  // https://github.com/aappleby/smhasher/blob/master/src/MurmurHash3.cpp

namespace hasher {

// converts an array of unsigned char to string of hexadecimal numbers
std::string UCharsToString(std::span<const unsigned char> data) {
    std::ostringstream ss;
    for (const auto ch : data) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<const unsigned int>(ch);
    }
    return ss.str();
}

// returns the hash of the input string as a string of hexadecimal numbers
// obtained based on the algorithm SHA-256
std::string HashSHA256(const std::string& source_str, const std::string& salt) {
    unsigned char hash[SHA256_DIGEST_LENGTH];  // SHA256_DIGEST_LENGTH = 32

    std::string data = source_str + salt;
    const unsigned char* source_data = reinterpret_cast<const unsigned char*>(data.c_str());
    SHA256(source_data, data.size(), hash);

    return UCharsToString(hash);
}

// returns the hash of the input string as a string of hexadecimal numbers
// obtained based on the algorithm MurmurHash3
std::string MurmurHash(const std::string& source_str, const std::string& seed_str) {
    unsigned char hash[32];

    const unsigned char* source_data = reinterpret_cast<const unsigned char*>(source_str.c_str());

    uint32_t seed = static_cast<uint32_t>(std::stoi(seed_str));

    MurmurHash3_x86_32(source_data, source_str.size(), seed, &hash);

    return UCharsToString(hash);
}
}  // namespace hasher
