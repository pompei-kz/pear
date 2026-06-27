
#include <iostream>
#include "resources.hpp"

int main()
{
  const auto lang = "C++";
  std::cout << "LtLGX20f6H :: Hello and welcome to " << lang << "!\n";

  for (int i = 1; i <= 5; i++) {
    std::cout << "MrJu6qyPMo :: i = " << i << std::endl;
  }

  std::cout << resources::text_file_txt << "__ HI __" << std::endl;

  return 0;
}
