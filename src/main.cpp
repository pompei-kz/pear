#include <iostream>

#include "resources.hpp"

int main()
{
  const auto lang = "C++";
  std::cout << "Hello and welcome to " << lang << "!\n";

  for (int i = 1; i <= 5; i++) {
    std::cout << "i = " << i <<  std::endl;
  }

  std::cout << resources::text_file_txt ;

  return 0;
}
