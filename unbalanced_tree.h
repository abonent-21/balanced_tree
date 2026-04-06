struct Leaf{
    void* data;
    int type_data;
    struct Leaf* left_node;
    struct Leaf* right_node;
    struct Leaf* parent;
};


struct Leaf* create_new_node(void* data, int type_data);

void insert_new_node(struct Leaf** head, struct Leaf* node, int (*cmp_f)(void* l, void* r));

void print_tree(struct Leaf* head);

void delete_node(struct Leaf** head, struct Leaf* node, int type_data);

