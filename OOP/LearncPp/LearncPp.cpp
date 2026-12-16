
//#include<stdio.h>
//#include<string.h>
//
//char strA[80] = "everything in c is simple xd";
//char strB[80];

//void my_strcpy( const char* src, char* dst )
//{
//  while (*src != '\0')
//  {
//    *dst = *src;
//    dst++;
//    src++;
//  }
//  *dst = '\0';
//}
//
//void my_strrev( char* src, char* dst )
//{
//  char* first_char = src;
//  while (*src != '\0')
//  {
//    src++;
//  }
//  src--;
//  while (src != first_char)
//  {
//    *dst++ = *src--;
//  }
//  *dst++ = *first_char;
//  *dst = '\0';
//}
//
//int my_strlen( const char* str )
//{
//  int count = 0;
//  while (*str != '\0')
//  {
//    count++;
//    str++;
//  }
//  return count;
//}
//
////char str[20] = "Hello ";
////strcat(str, "World");  // str becomes "Hello World"
//
//char stro[30] = "soczki ";
//
//
//void my_strcat( char* str, const char add[] )
//{
//  while (*str != '\0')
//  {
//    str++;
//  }
//
//  while (*add != '\0')
//  {
//    *str++ = *add++;
//  }
//  *str = '\0';
//  
//}

// strchr("hello", 'e');  // returns pointer to 'e' in "hello"

//char* my_strchr( char* str, char c)
//{
//  while (*str != '\0')
//  {
//    if (*str == c)
//    {
//      return str;
//    }
//    str++;
//  }
//  return NULL;
//}
//
//struct Person
//{
//  char fname[30];
//  char lname[30];
//  int age;
//  float some_value;
//};
//
//
//
//void printPerson(Person* p)
//{
//  printf("%s ", p->fname);
//  printf("%s", p->lname);
//}
//
//char arr1[40] = "Ted";
//char arr2[] = "ted";
//const char* teddirectly = "ted";
//
//char multi[5][5];
//
//int main(void)
//{
//  Person p;
//
//  strcpy_s(p.fname, "Gangron");
//  strcpy_s(p.lname, "Lords");

//  Person* my_ptr;
//  my_ptr = &p;
//
//  printPerson(my_ptr);
//
//  char x = 'e';
//
//  teddirectly = &x;
//
//  printf(" %s", teddirectly);
//
//
//
//
//  return 0;
//}

#include <stdio.h>
#define ROWS 5
#define COLS 10

int multi[ROWS][COLS];
int oned[ROWS];

int main(void)
{
  //int row, col;
  //for (row = 0; row < ROWS; row++)
  //{
  //  for (col = 0; col < COLS; col++)
  //  {
  //    multi[row][col] = row * col;
  //  }
  //}

  //for (row = 0; row < ROWS; row++)
  //{
  //  for (col = 0; col < COLS; col++)
  //  {
  //    printf("%d  ", multi[row][col]);
  //    printf("%d ", *(*(multi + row) + col));
  //  }
  //  printf("\n");
  //}


  for (int row = 0; row < ROWS; row++)
  {
    *(oned + row) = row;
  }

  for (int row = 0; row < ROWS; row++)
  {
    printf("%d", *(oned + row));
  }

  return 0;
}