
#include <stdio.h>
#include <stdlib.h>

typedef struct NODE{
    int value;
    struct NODE* next;
}node,*nodePTR;

nodePTR CreateList(int num){
    nodePTR head=(nodePTR)malloc(sizeof(node));
    if(head==NULL)return NULL;
    head->value=num;
    head->next=NULL;
    return head;
}

nodePTR ListAddFromHead(nodePTR head,int num){
   nodePTR newnode=(nodePTR)malloc(sizeof(node));
   newnode->next=head;
   newnode->value=num;
   return newnode;
}

nodePTR ListAddFromTail(nodePTR head,int num){
   nodePTR newnode=(nodePTR)malloc(sizeof(node));
   nodePTR tail=head;
   while(tail->next){
    tail=tail->next;
   }
   newnode->next=NULL;
   tail->next=newnode;
   newnode->value=num;
   return head;
}

nodePTR ListRemoveHead(nodePTR head){
    if (head) {
        nodePTR p = head->next;
        free(head);
        return p;
}
    return NULL;
}

nodePTR ListRemoveTail(nodePTR head){
    if (head == NULL) {
        return NULL;
    }
    if (head->next == NULL) {
        free(head);
        return NULL;
    }
    nodePTR tail=head;
    while(tail->next->next){
        tail=tail->next;
    }
    free(tail->next);
    tail->next=NULL;
    return head;
}

void FreeList(nodePTR head){
    nodePTR cur = head;
    while(cur){
        nodePTR tmp = cur->next;
        free(cur);
        cur = tmp;
    }
}
