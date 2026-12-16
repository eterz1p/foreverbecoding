#ifndef MY_SLIST_H
#define MY_SLIST_H

/**
 * Represents an entry in a singly-linked list.
 */
typedef struct _MySListEntry MySListEntry;

/**
 * Value stored in a list.
 */
typedef void* MySListValue;

/**
 * Frees the passed list
 * 
 * @param list  The list to free
 */
void my_slist_free(MySListEntry** list);


/**
 * Append a value to the end of the list.
 * 
 * @param list  Pointer to the list to append to.
 * @param data  The value to append.
 * @return      Pointer to a new entry or NULL if something 
 *              went wrong.
 */
MySListEntry* my_slist_append(MySListEntry** list, MySListValue data);

/**
 * Prepend a value to the start of the list.
 * 
 * @param list  Pointer to the list to prepend to.
 * @param data  The value to prepend.
 * @return      Pointer to a new entry or NULL if
 *              something went wrong.
 */
MySListEntry* my_slist_prepend(MySListEntry** list, MySListValue data);

/**
 * Return the length of a linked list.
 * 
 * @param list  Pointer to a linked-list.
 * @return Length of a linked list as unsigned int.
 */
unsigned int my_slist_length(MySListEntry* list);


#endif /* MY_SLIST_H */