#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "unbalanced_tree.h"


int cmp_int(void* l, void* r){
    int l1 = *(int*)l;
    int r1 = *(int*)r;
    
    if (r1 >= l1){
        return 1;
    }
    return 0;
}

int cmp_str(void* l, void* r){
    char* str1 = (char*)l;
    char* str2 = (char*)r;

    if (strcmp(str1, str2) < 0){
        return 1;
    }
    
    return 0;

}


int main() {
    struct Leaf* root = NULL;
    int choice = 0;

    while (1) {
        printf("\nМеню:\n");
        printf("1. Добавить узел\n");
        printf("2. Удалить узел\n");
        printf("3. Напечатать дерево\n");
        printf("4. Выход\n");
        printf("выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            // clear buffer
            while(getchar() != '\n'); 
            continue;
        }

        switch (choice) {
            case 1: {
                int t_data;
                printf("Выберите тип данных (1 - INT; 2 - STRING): ");
                
                while (1) {
                    if (scanf("%d", &t_data) != 1 || (t_data != 1 && t_data != 2)) {
                        printf("Ошибка. Пожалуйста, введите 1 или 2: ");
                        // clear buffer
                        while(getchar() != '\n'); 
                        continue;
                    }
                    break;
                }
                
                if (t_data == 1) { // int type
                    int value_int = 0;
                    printf("Введите число для добавления: ");
                    scanf("%d", &value_int);
                
                    int* new_data = (int*)malloc(sizeof(int));
                    *new_data = value_int;
                
                    struct Leaf* new_node = create_new_node(new_data, 1);
                    insert_new_node(&root, new_node, cmp_int);
                    printf("Число [%d] успешно добавлено!\n", value_int);
                    
                } else if (t_data == 2) { // string type
                    char buffer[256]; // buffer to read line
                    printf("Введите строку для добавления (без пробелов): ");
                    scanf("%255s", buffer);
                    
                    
                    char* new_str = (char*)malloc(strlen(buffer) + 1);
                    strcpy(new_str, buffer); 
                    
                    struct Leaf* new_node = create_new_node(new_str, 2);
                    insert_new_node(&root, new_node, cmp_str); 
                    printf("Строка [%s] успешно добавлена!\n", new_str);
                }
                break;
            }
            case 2: {
                int t_data;
                printf("Тип удаляемого узла (1 - INT; 2 - STRING): ");
                
                while (1) {
                    if (scanf("%d", &t_data) != 1 || (t_data != 1 && t_data != 2)) {
                        printf("Ошибка. Пожалуйста, введите 1 или 2: ");
                        while(getchar() != '\n'); 
                        continue;
                    }
                    break;
                }

                struct Leaf tmp_node_to_find_taget;

                if (t_data == 1) {
                    int value_int;
                    printf("Введите число для удаления: ");
                    scanf("%d", &value_int);
                    
                    tmp_node_to_find_taget.data = &value_int; 
                    delete_node(&root, &tmp_node_to_find_taget, 1);
                    
                } else if (t_data == 2) {
                    char buffer[256];
                    printf("Введите строку для удаления: ");
                    scanf("%255s", buffer);
                    
                    tmp_node_to_find_taget.data = buffer; // Для строки можно передать адрес буфера напрямую
                    delete_node(&root, &tmp_node_to_find_taget, 2);
                }
                
                printf("Операция удаления завершена.\n");
                break;
            }
            case 3: {
                printf("\n--- Структура дерева ---\n");
                if (root == NULL) {
                    printf("Дерево пусто.\n");
                } else {
                    print_tree(root);
                }
                break;
            }
            case 4: {
                printf("Выход из программы.\n");
                return 0;
            }
            default: {
                printf("Неверная команда. Введите число от 1 до 4.\n");
                break;
            }
        }
    }
    
    return 0;
}