#include <stdio.h>

typedef struct home_s home_t;

void print_village(home_t* first_home);

typedef struct {

  int has_bathroom;

  int has_kitchen;

} rooms_t;

typedef struct home_s {
  
  char* name;

  int numppl;
  
  rooms_t vrooms;

  struct home_s* next_home;

} home_t;

void print_village(home_t* first_home)
{
  for (home_t* cur = first_home; cur != NULL; cur = cur->next_home)
  {
    printf("House: %s, People: %d, Bathroom: %d, Kitchen: %d\n",
            cur->name,
            cur->numppl,
            cur->vrooms.has_bathroom,
            cur->vrooms.has_kitchen);
  }
}

int main()
{
home_t dom_lanka = {
      "Dom lanka",
      4,
      .vrooms = {1, 1},
      NULL,
    };

     home_t dom_sasiada = {
      "Dom sasiada",
      3,
      .vrooms = {1, 1},
      &dom_lanka,
    };

   home_t moj_dom = { 
      .name = "Moj domek",
      .numppl = 5,
      .vrooms = {1, 1},
      &dom_sasiada,
    };

   dom_lanka.next_home = &moj_dom;

   print_village(&moj_dom);

  return 0;
}








