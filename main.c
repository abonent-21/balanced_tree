#include <stdio.h>
#include "unbalanced_tree.h"


int main(){

    struct Leaf* root = NULL;

    int num = 10;
    int t = 1;


    root = create_new_node(&num, &t);

    

    print_tree(root);
    
    return 0;
}