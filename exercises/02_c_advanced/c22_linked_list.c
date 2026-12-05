/* c22_linked_list: a node owns its next pointer; the list owns every node.
 *
 * Finish push_front() so it links a new node in front of the current head,
 * make list_length() and list_sum() walk the whole chain, and make list_free()
 * release every node.  Freeing only the head leaks the rest.
 *
 * Note: each Node is a separate malloc and the `next` pointer is the only link
 * to the rest of the list; overwriting it without freeing the target leaks
 * every node after it.
 *
 * From TS: object links are GC roots; a dropped list is collected. Here every
 * node is a separate allocation, so losing the head pointer leaks the chain.
 */
#include "cztest.h"
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

void push_front(Node **head, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return;
    }
    node->value = value;
    node->next = *head;
    *head = node;
}

size_t list_length(const Node *head)
{
    size_t len = 0;
    if (head != NULL){
        for (Node *cur = head; cur != NULL; cur = cur->next){
            len++;
        }
    }
    return len;
}

long list_sum(const Node *head)
{
    long sum = 0;
    if (head != NULL){
        for (Node *cur = head; cur != NULL; cur = cur->next){
            sum += cur->value;
        }
    }
    return sum;
}

void list_free(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Node *head = NULL;
    push_front(&head, 1);
    push_front(&head, 2);
    push_front(&head, 3);

    CZ_CHECK(head != NULL && head->value == 3);
    CZ_CHECK_INT((long)list_length(head), 3);
    CZ_CHECK_INT(list_sum(head), 6);

    list_free(head);
    return cztest_summary();
}
