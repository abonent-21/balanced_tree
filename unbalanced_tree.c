#include <stdio.h>
#include <stdlib.h>


struct Leaf{
    void* data;
    int* type_data;
    struct Leaf* left_node;
    struct Leaf* right_node;
};


struct Leaf* create_new_node(void* data, int* type_data){
    struct Leaf* new_node = (struct Leaf*)malloc(sizeof(struct Leaf));

    new_node->data = data;
    new_node->type_data = type_data;
    new_node->left_node = NULL;
    new_node->right_node = NULL;

    return new_node;
}

void insert_new_node(struct Leaf** head, struct Leaf* node, int (*cmp_f)(void* l, void* r)){
    if (*head == NULL){
        printf("Tree is empty.");
        return;
    }

    struct Leaf* tmp = *head;

    while (tmp->left_node != NULL & tmp->right_node != NULL){

        if (cmp_f(tmp->data, node->data) != 0){
            if (tmp->left_node == NULL){
                tmp->left_node = node;
            }
            else{
               tmp = tmp->left_node; 
            }
        }
        else{
            if (tmp->right_node == NULL){
                tmp->right_node = node;
            }
            else{
                tmp = tmp->right_node;
            }
        }
    }

    if (cmp_f(tmp->data, node->data) != 0){
        tmp->left_node = node; 
    }
    else{
        tmp->right_node = node;        
    }

}

void print_str(void* data){
    char* str = (char*)data;
    printf("%s ", str);
}

void print_int(void* data){
    int num = *(int*)data;
    printf("%d ", num);
}

void print_tree(struct Leaf* head){
    
    if (head != NULL){
        if (*head->type_data == 1){
            print_int(head->data);
        }
        else if (*head->type_data == 0){
            print_str(head->data);
        }
        if (head->left_node != NULL){
            print_tree(head->left_node);
        }
        if (head->right_node != NULL){
        
            print_tree(head->right_node);
        }
    }
    return;
}