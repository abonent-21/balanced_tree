#include <stdio.h>
#include "unbalanced_tree.h"


int cmp_int(void* l, void* r){
    int l1 = *(int*)l;
    int r1 = *(int*)r;
    
    if (r1 >= l1){
        return 1;
    }
    else{
        return 0;
    }
}

int main(){

    struct Leaf* root = NULL;

    int num = 10;
    int INT = 1;


    root = create_new_node(&num, &INT);

    int data[5] = {10, 11, 2, 13, 100};

    for (int i = 0; i < 5; i++){
        struct Leaf* node = create_new_node(&data[i], &INT);
        insert_new_node(&root, node, cmp_int);
    }

    print_tree(root);
    printf("\n");
    
    return 0;
}