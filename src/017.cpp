#include<iostream>
#include<string>
#include<vector>

std::string num_to_string(int n) {
  const std::string AND = "and", HUNDRED = "hundred";

  const std::vector<std::string> digits = {
    "one", "two", "three", "four", "five", "six", "seven", "eight", "nine"
  };
  const std::vector<std::string> teens = {
    "eleven",
    "twelve",
    "thirteen",
    "fourteen",
    "fifteen",
    "sixteen",
    "seventeen",
    "eighteen",
    "nineteen"
  };
  const std::vector<std::string> tens = {
    "ten",
    "twenty",
    "thirty",
    "forty",
    "fifty",
    "sixty",
    "seventy",
    "eighty",
    "ninety"
  };

  if (n <= 0 || n > 1000)
    exit(EXIT_FAILURE);
  else if (n == 1000)
    return "onethousand";
  else if (n % 10 == 0 && n < 100)
    return tens[(n / 10) - 1];
  else if (n % 100 == 0)
    return digits[(n / 100) - 1] + HUNDRED;
  else if (n % 10 == 0)
    return digits[(n / 100) - 1] + HUNDRED + AND + tens[((n % 100) / 10) - 1];
  else if (n < 10)
    return digits[n - 1];
  else if (n < 20)
    return teens[n - 10 - 1]; 
  else if (n < 100)
    return tens[(n / 10) - 1] + digits[(n % 10) - 1];

  std::string s = digits[(n / 100) - 1] + HUNDRED + AND;
  if ((n % 100) < 20 && (n % 100) > 10)
    s.append(teens[(n % 100) - 10 - 1]);
  else
    s.append(tens[((n % 100) / 10) - 1] + digits[(n % 10) - 1]);
  return s;
}

int main() {
  size_t total = 0;
  for (int i = 0; i < 1000; i++)
    total += num_to_string(i + 1).size();
  std::cout << total << std::endl;

  return 0;
}
