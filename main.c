#include <stdio.h>

#include "vector.h"

#define int_val(n) &(int){(n)}
#define int_type   *(int*)

int main(void)
{
  Vector arr_int = VEC(int);
  vec_push(arr_int, int_val(1));
  vec_push(arr_int, int_val(5));
  vec_push(arr_int, int_val(3));
  vec_push(arr_int, int_val(2));
  vec_push(arr_int, int_val(4));

  const int x = int_type vec_get(arr_int, 2);
  printf("%d", x);

  vec_destroy(&arr_int, nullptr);
  return 0;
}
