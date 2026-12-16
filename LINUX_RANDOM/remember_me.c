#include <stdio.h>

// printf("%d", val);    // int
// printf("%ld", lval);  // long  
// printf("%zu", sval);  // size_t (unsigned)
// printf("%td", pval);  // ptrdiff_t (signed)

int main(void)
{
  printf("FOR LOOP => for (initialize things; loop if this is true; do this after each loop)\n"
         "ARRAYS => arrays are just pointers to the first element under the hood!\n"
         "ARRAYS => When you pass array to a funciton you're actually passing the pointer to the first element\n"
         "ARRAYS => You can take sizeof on the array and then divide it sizeof each element only in the scope you've declared this array\n"
         "ARRAYS => a[5] = {22, 37, 3490} same as -> int a[5] = {22, 37, 3490, 0, 0} FEWER OKAY BUT MORE NOT!\n"
         "TO SUPPRES WARNINGS => -w when gcc'ing\n"
         "WHEN PASSING 2D arrays preffered syntax => int [][5] / left most dimension can always be empty!\n"
         "Deep copy follows pointers in stucts and copies the data they point to ass well.\n"
         "Shallow copy just copies the poointers but not the things they point to.\n"
         "printf(procent d) => int\n"
         "printf(procent ld) => long\n"
         "printf(procent zu) => size_t(unsigned)\n"
         "printf(procent td) => ptrdiff_t (signed)\n"
          ); 
      
  return 0;
}
