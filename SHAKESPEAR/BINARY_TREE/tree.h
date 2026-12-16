#ifndef ETER_TREE_H_
#define ETER_TREE_H_

struct EterNode {
    void* data;
    struct EterNode* left;
    struct EterNode* right;
};

typedef struct {
    struct EterNode* root;       
    int (*compare_data)(void*, void*);
} EterTree;

int eter_tree_insert(EterTree* tree, void* data);
void* eter_tree_retrive(EterTree* tree, void* data_cos);

#endif
