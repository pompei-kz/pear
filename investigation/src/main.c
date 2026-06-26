#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>

extern uint32_t add(uint32_t a, uint32_t b);

int main(void)
{
  uint32_t result = add(10, 20);

  printf("%"PRIu32"\n", result);

  return 0;
}
