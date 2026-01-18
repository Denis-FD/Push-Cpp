#include <functional>
#include <gtest/gtest.h>
#include <unordered_set>
#include <vector>

#include "hasher.h"

using namespace hasher;
using namespace std::literals;

// checks the sha-256 algorithm for stability
bool TestSHA256Stability() {
    const std::string HELLO_WORLS_SHA256_HASH = "b94d27b9934d3e08a52e52d7da7dabfac484efe37a5380ee9088f7ace2efcde9"s;
    const std::string PASSWORD = "hello world"s;

    return HELLO_WORLS_SHA256_HASH == HashSHA256(PASSWORD, ""s);
}

// generates a vector of words whose length is equal to size
// using characters from the alphabet in number equal to words_count
std::vector<std::string> GenerateWords(const std::string& alphabet, uint32_t size, size_t words_count) {
    std::vector<std::string> res_words;
    res_words.reserve(words_count);

    std::vector<uint32_t> indixes(size, 0);  // Indexes of characters in the alphabet

    uint32_t i = 0;
    while (true) {
        // Forming a row based on the current indexes
        std::string word;
        for (uint32_t j = 0; j < size; ++j) {
            word += alphabet[indixes[j]];
        }
        res_words.push_back(word);

        // Moving on to the next combination of indexes
        int pos = size - 1;
        while (pos >= 0 && indixes[pos] == alphabet.size() - 1) {
            indixes[pos] = 0;
            --pos;
        }

        ++i;
        if (pos < 0 || i == words_count) {
            break;
        }

        indixes[pos]++;
    }
    return res_words;
}

bool TestCollisions(const std::function<std::string(const std::string&, const std::string&)>& hasher,
                    const std::string& salt) {
    const size_t PAS_SIZE = 8;
    const size_t PAS_COUNT = 1e5;
    const size_t LETTER_COUNT = 26;

    // fills in the alphabet
    std::string alphabet(LETTER_COUNT, 'a');
    for (size_t i = 0; i < LETTER_COUNT; ++i) {
        alphabet[i] += i;
    }
    // generates passwords
    std::vector<std::string> passwords = GenerateWords(alphabet, PAS_SIZE, PAS_COUNT);

    std::unordered_set<std::string> hashes;
    hashes.reserve(PAS_COUNT);

    for (size_t i = 0; i < PAS_COUNT; ++i) {
        hashes.emplace(hasher(passwords[i], salt));
    }

    return passwords.size() == hashes.size();
}

TEST(ClientLibTest, HasherSHA256Stability) {
    ASSERT_TRUE(TestSHA256Stability());
}

TEST(ClientLibTest, TestHasherCollisions) {
    const std::string salt = "12345"s;
    const std::string seed = "12345"s;
    ASSERT_TRUE(TestCollisions(HashSHA256, salt));
    ASSERT_TRUE(TestCollisions(MurmurHash, seed));
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
