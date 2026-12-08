#include "avlset.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

struct node {
    int32_t key;
    int height;
    size_t size;
    int64_t sum; 
    struct node *left;
    struct node *right;
};

struct AvlSet {
    struct node *root; 
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

static void free_tree(struct node *now)
{
    if (now == NULL) 
    {
        return; 
    }
    free_tree(now->left);
    free_tree(now->right);
    free(now);              
}

void avlset_clear(AvlSet *set) 
{
    if (set == NULL) return; 
    free_tree(set->root);
    set->root = NULL;        
}

void avlset_destroy(AvlSet *set) 
{
    if (set == NULL) return;
    avlset_clear(set);       
    free(set);               
}
static inline int max(int a, int b) {
    return (a > b) ? a : b;
}

static inline int get_height(struct node *n) {
    return n ? n->height : 0;
}

static inline size_t get_size(struct node *n) {
    return n ? n->size : 0;
}

static inline int64_t get_sum(struct node *n) {
    return n ? n->sum : 0;
}

static void update_node(struct node *node)
{
    if (node == NULL) return;
    node->height = max(get_height(node->left), get_height(node->right)) + 1;
    node->size = get_size(node->left) + get_size(node->right) + 1;
    node->sum = get_sum(node->left) + get_sum(node->right) + node->key;
}

static struct node *rotate_right(struct node *root)
{
    struct node *new_root = root->left;
    struct node *new_root_r = new_root->right;
    
    new_root->right = root;
    root->left = new_root_r;
    
    update_node(root);
    update_node(new_root);
    
    return new_root;
}

static struct node *rotate_left(struct node *root)
{
    struct node *new_root = root->right;
    struct node *new_root_l = new_root->left;
    
    new_root->left = root;
    root->right = new_root_l;
    
    update_node(root);
    update_node(new_root);
    
    return new_root;
}

static struct node *rebalance(struct node *root)
{
    if (root == NULL) return NULL;
    update_node(root);
    int balance = get_height(root->left) - get_height(root->right);
    if (balance > 1) 
    {
        if (get_height(root->left->left) < get_height(root->left->right)) 
        {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (balance < -1) 
    {
        if (get_height(root->right->right) < get_height(root->right->left)) 
        {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}

static struct node *avl_insert(struct node *root, int32_t key)
{
    if (root == NULL)
    {
        struct node *new_node = malloc(sizeof(struct node));
        new_node->key = key;
        new_node->left = NULL;
        new_node->right = NULL;
        new_node->height = 1; 
        new_node->size = 1;   
        new_node->sum = key; 
        return new_node;
    }
    if (key == root->key) return root; 
    
    if (key < root->key) root->left = avl_insert(root->left, key);
    else root->right = avl_insert(root->right, key);
    
    return rebalance(root);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set == NULL) return;
    set->root = avl_insert(set->root, key);
}

static struct node *avl_delete(struct node *root, int32_t key)
{
    if (root == NULL) 
    {
        return NULL;
    }

    if (key < root->key) 
    {
        root->left = avl_delete(root->left, key);
    } 
    else if (key > root->key) 
    {
        root->right = avl_delete(root->right, key);
    } 
    else 
    {
        if (root->left == NULL) 
        {
            struct node *temp = root->right;
            free(root);
            return temp;
        } 
        else if (root->right == NULL) 
        {
            struct node *temp = root->left;
            free(root);
            return temp;
        }
        
        struct node *min_right = root->right;
        while (min_right->left != NULL) 
        {
            min_right = min_right->left;
        }
        
        root->key = min_right->key;
        root->right = avl_delete(root->right, min_right->key);
    }

    return rebalance(root);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set == NULL) return;
    set->root = avl_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL) return false;
    
    struct node *now = set->root;
    while (now != NULL) 
    {
        if (key == now->key) 
        {
            return true;
        }
        else if (key < now->key) 
        {
            now = now->left;
        }
        else 
        {
            now = now->right;
        }
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) return false;
    
    struct node *now = set->root;
    struct node *ans = NULL;

    while (now != NULL)
    {
        if (now->key > key)
        {
            ans = now;       
            now = now->left; 
        }
        else
        {
            now = now->right; 
        }
    }
    
    if (ans != NULL) {
        *result = ans->key;
        return true;
    }
    return false;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) return false;
    
    struct node *now = set->root;
    struct node *ans = NULL;

    while (now != NULL)
    {
        if (now->key < key)
        {
            ans = now;      
            now = now->right;
        }
        else
        {
            now = now->left; 
        }
    }
    
    if (ans != NULL) {
        *result = ans->key;
        return true;
    }
    return false;
}

static struct node *kth(struct node *root, size_t k)
{
    if (root == NULL) 
    {
        return NULL;
    }

    size_t left_size = (root->left != NULL) ? root->left->size : 0;

    if (k < left_size) 
    {
        return kth(root->left, k);
    }
    else if (k == left_size) 
    {
        return root;
    }
    else 
    {
        return kth(root->right, k - left_size - 1);
    }
}

static size_t rank(struct node *root, int32_t key)
{
    size_t count = 0;
    struct node *now = root;
    
    while (now != NULL)
    {
        if (key <= now->key) 
        {
            now = now->left;
        }
        else 
        {
            count += get_size(now->left) + 1;
            now = now->right;
        }
    }
    return count;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    if (set == NULL || result == NULL) return false;
    
    struct node *ans = kth(set->root, (size_t)k);
    if (ans != NULL) {
        *result = ans->key;
        return true;
    }
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    if (set == NULL) return 0;
    return (uint32_t)rank(set->root, key);
}

static uint32_t range_count(struct node *root, int32_t left, int32_t right)
{
    if (root == NULL) return 0;

    if (root->key < left) 
    {
        return range_count(root->right, left, right);
    }
    if (root->key > right) 
    {
        return range_count(root->left, left, right);
    }
    
    return 1 + range_count(root->left, left, right) 
             + range_count(root->right, left, right);
}

static int64_t range_sum(struct node *root, int32_t left, int32_t right)
{
    if (root == NULL) return 0;

    if (root->key < left) 
    {
        return range_sum(root->right, left, right);
    }
    if (root->key > right) 
    {
        return range_sum(root->left, left, right);
    }
    
    return root->key + range_sum(root->left, left, right) 
                    + range_sum(root->right, left, right);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) return 0;
    return range_count(set->root, left, right);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) return 0;
    return range_sum(set->root, left, right);
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
