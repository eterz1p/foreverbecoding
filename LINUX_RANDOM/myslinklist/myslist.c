/* Singly-linked list */

#include <stdlib.h>

#include "myslist.h"

struct _MySListEntry {
  MySListValue data;
  MySListEntry* next;
};

void my_slist_free(MySListEntry** list)
{
  if ( *list == NULL ) {
    return;
  }

  MySListEntry* iter;
  MySListEntry* dummy;

  iter = *list;

  while ( iter != NULL ) {

    dummy = iter->next;

    free(iter);

    iter = dummy;

  }

  *list = NULL;

}

MySListEntry* my_slist_prepend(MySListEntry** list, MySListValue data)
{
  MySListEntry* newentry;

  newentry = malloc(sizeof(MySListEntry));

  if (newentry == NULL) {
    return NULL;
  }

  newentry->data = data;
  newentry->next = *list;

  *list = newentry;

  return newentry;
}


MySListEntry* my_slist_append(MySListEntry** list, MySListValue data)
{
  MySListEntry* iter;
  MySListEntry* newentry;
  
  newentry = malloc(sizeof(MySListEntry));

  if (newentry == NULL) {
    return NULL;
  }

  newentry->data = data;
  newentry->next = NULL;

  if ( *list == NULL ) {

    *list = newentry;

  } else {

   for ( iter = *list; iter->next != NULL; iter = iter->next )
   ;

    iter->next = newentry;
  }
  
  return newentry;
}

unsigned int my_slist_length(MySListEntry* list)
{
  MySListEntry* iter;
  unsigned int length;

  length = 0;
  iter = list;
  
  while ( iter != NULL ) {

    length++;

    iter = iter->next;

  }
   
  return length;
}
