#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct Leaf{
    void* data;
    int type_data;
    struct Leaf* left_node;
    struct Leaf* right_node;
    struct Leaf* parent;
};


struct Leaf* create_new_node(void* data, int type_data){
    struct Leaf* new_node = (struct Leaf*)malloc(sizeof(struct Leaf));

    new_node->data = data;
    new_node->type_data = type_data;
    new_node->left_node = NULL;
    new_node->right_node = NULL;
    new_node->parent = NULL;

    return new_node;
}

void insert_new_node(struct Leaf** head, struct Leaf* node, int (*cmp_f)(void* l, void* r)){
    if (*head == NULL){
        *head = node;
        return;
    }

    struct Leaf* tmp = *head;

    while (1){

        if (cmp_f(tmp->data, node->data) == 0){
            if (tmp->left_node != NULL){
                tmp = tmp->left_node;
                continue;
            }
            else{
                node->parent = tmp;
                tmp->left_node = node;
                return; 
            }
        }
        else{
            if (tmp->right_node != NULL){
                tmp = tmp->right_node;
                continue;
            }
            else{
                node->parent = tmp;
                tmp->right_node = node;
                return;
            }
        }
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

void print_node_int(struct Leaf* node){
    print_int(node->data);
}

void print_node_str(struct Leaf* node){
    print_str(node->data);
}

void print_tree(struct Leaf* head){
    
    if (head != NULL){
        if (head->type_data == 1){
            print_int(head->data);
        }
        else if (head->type_data == 2){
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

struct Leaf* find_node(struct Leaf** head, struct Leaf* node_target, int type_data){

    struct Leaf* current = *head;

    
    while (current != NULL) {
        
        if (type_data == 1){ // node_target is INT type
            int target_val = *(int*)node_target->data;
            int current_val = *(int*)current->data;
            if (current_val == target_val) {
                return current;
            }
            
            if (target_val < current_val) {
                current = current->left_node;
            } else {
                current = current->right_node;
            }
        }
        else{ // node_target is STRING type
            char* target_val = (char*)node_target->data; 
            char* current_val = (char*)current->data;
            if (strcmp(current_val, target_val) == 0) {
                return current;
            }
           
            if (strcmp(current_val, target_val) < 0) {
                current = current->left_node;
            } else {
                current = current->right_node;
            }
        }
        
    }
    return NULL;
}



void delete_node(struct Leaf** head, struct Leaf* node, int type_data){
    if (*head == NULL){
        printf("Tree is empty!");
        return;
    }

    struct Leaf* target_node = find_node(head, node, type_data);

    // case, when we only have one node
    if (target_node != NULL && target_node->right_node == NULL && target_node->left_node == NULL){
        
        
        if (target_node->parent != NULL) { 
            if (target_node->parent->right_node == target_node){
                target_node->parent->right_node = NULL;
            }
            else if (target_node->parent->left_node == target_node) {
                target_node->parent->left_node = NULL;
            }
        } else {
            *head = NULL;
        }

        free(target_node);
        return;
    }

    
    // case, when node has a child left side
    if (target_node != NULL && target_node->right_node != NULL && target_node->left_node == NULL){
        
        struct Leaf* child = target_node->right_node;
        
        if (target_node->parent != NULL) {
            if (target_node->parent->right_node == target_node) target_node->parent->right_node = child;
            else target_node->parent->left_node = child;
        } else {
            *head = child;
        }
        child->parent = target_node->parent;
        
        free(target_node);
        return;
    }

    // case, when node has a child right side
    if (target_node != NULL && target_node->right_node == NULL && target_node->left_node != NULL){
        
        struct Leaf* child = target_node->left_node;
        
        if (target_node->parent != NULL) {
            if (target_node->parent->right_node == target_node) target_node->parent->right_node = child;
            else target_node->parent->left_node = child;
        } else {
            *head = child;
        }
        child->parent = target_node->parent;
        
        free(target_node);
        return;
    }


    // case, when node has two childs
    if (target_node != NULL && target_node->right_node != NULL && target_node->left_node != NULL){
        
        struct Leaf* tmp = target_node->right_node;

        // go down to right part of target node 
        while (tmp->left_node != NULL){ 
            tmp = tmp->left_node;
        }

        //repalace target node data to right side node data
        free(target_node->data);
        target_node->data = tmp->data;


        // save childs
        if (tmp->parent->right_node == tmp){
            if (tmp->right_node != NULL){
                tmp->parent->right_node = tmp->right_node;
                tmp->right_node->parent = tmp->parent;
            }
            else{
                tmp->parent->right_node = NULL;
            }
           
        }
        else if (tmp->parent->left_node == tmp){
            if (tmp->right_node != NULL){
                tmp->parent->left_node = tmp->right_node; 
                tmp->right_node->parent = tmp->parent;
            }
            else{
                tmp->parent->left_node = NULL;
            }
        }
        
        free(tmp);
    }
    return; 

}