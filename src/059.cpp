#include<bitset>
#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
#include<vector>

std::vector<std::bitset<8>> read_data(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open the file." << std::endl;
    exit(1);
  }
  std::string data;
  std::getline(file, data);
  file.close();

  std::vector<std::bitset<8>> tokens;
  std::string token;
  std::istringstream stream(data);

  while (std::getline(stream, token, ','))
    tokens.push_back(std::bitset<8>(std::stoi(token)));
  return tokens;
}

std::string decrypt(
  const std::vector<std::bitset<8>>& data,
  std::vector<std::bitset<8>>& key
) {
  if (data.size() < key.size()) {
    std::cerr << "Error: `data` must be longer than `key`." << std::endl;
    exit(1);
  }
  std::string msg;
  for (size_t i = 0; i < data.size(); i++)
    msg.push_back((char)(data[i] ^ key[i % key.size()]).to_ulong());
  return msg;
}

int main() {
  const std::vector<std::bitset<8>> data = read_data("docs/0059_cipher.txt");

  std::vector<std::bitset<8>> key;
  std::string msg;
  int sum = 0, start = static_cast<int>('a'), end = static_cast<int>('z');
  for (int k = start; k <= end; k++) {
    for (int e = start; e <= end; e++) {
      for (int y = start; y <= end; y++) {
        key.push_back(std::bitset<8>(k));
        key.push_back(std::bitset<8>(e));
        key.push_back(std::bitset<8>(y));
        if ((msg = decrypt(data, key)).find("Euler") != std::string::npos) {
          for (const auto& c : msg)
            sum += c;
          std::cout << sum << std::endl;
          return 0;
        }
        key.clear();
      }
    }
  }
  return 1;
}
