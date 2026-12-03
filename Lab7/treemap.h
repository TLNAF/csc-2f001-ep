#ifndef _TREEMAP_H_
#define _TREEMAP_H_

#include <cstdlib>
#include <iostream>

template <class K, class V>
struct treemap_t    {
    struct pair_t   {
        K key;
        V value;
    };

    struct node_t : pair_t {
        node_t* parent;
        node_t* left;
        node_t* right;
        node_t(node_t* parent) : parent (parent), left(nullptr), right(nullptr) {};
    };

    struct iterator_t   {
        node_t* cur;
        iterator_t(node_t* root) : cur (root)  {
            while (cur != nullptr && cur->left != nullptr)    {
                cur = cur->left;
            }
        };
        void next() {
            if (cur == nullptr) return;
            if (cur->right != nullptr)  {
                cur = cur->right;
                while (cur->left != nullptr)    {
                    cur = cur->left;
                }
            }
            else    {
                while (cur->parent != nullptr && cur == cur->parent->right) {
                    cur = cur->parent;
                }
                cur = cur->parent;
            }
        }
        iterator_t& operator ++()   {
            next();
            return *this;
        }
        bool operator != (const iterator_t& it) const {
            return this->cur != it.cur;
        }
        pair_t& operator *()    {
            return *cur;
        }   
    };

    node_t* root;
    treemap_t() : root(nullptr)   {};
    node_t* lookup(node_t** pcur, node_t* parent, const K* key, bool create)    {
        // Explores the tree recursively. Adds a new pair (create == true) or retrieves an existing pair (create == false)
        if (*pcur == nullptr) {
            if (create == false)    return nullptr;
            *pcur = new node_t {parent};
            (*pcur)->key = *key;
        }
        node_t* curr = *pcur;
        if (curr->key == *key)  return curr;
        if (curr->key > *key)   return lookup(&curr->left, curr, key, create);
        return lookup(&curr->right, curr, key, create); // else
    }

    void set_at(const K& key, const V& value) {
        // Creates the key in the map if it does not yet exist, and updates its value of it already exists.
        node_t* search = lookup(&this->root, nullptr, &key, true);
        search->value = value;
    }

    V& at(const K& key)   {
        // Retrieves the value associated to key
        node_t* search = lookup(&this->root, nullptr, &key, false);
        if (search == nullptr)  {
            std::cout << "Error: The key does not exist.";
            exit(1);
        }
        return search->value;
    }

    void display_helper(node_t* curr, std::string prefix)   {
        if (curr == nullptr)    {
            return;
        }
        display_helper(curr->left, prefix + "  ");
        std::cout << prefix << "(" << curr->key << ", " << curr->value << ")" << std::endl;
        display_helper(curr->right, prefix + "  ");
    }
    void display()  {
        display_helper(root, "");
    }

    iterator_t begin()  {
        return iterator_t {root};
    }

    V& operator [] (const K& key)   {
        node_t* node = lookup(&root, nullptr, &key, true);
        return node->value; 
    }

    iterator_t end()    {
        return iterator_t(nullptr);
    }
};

#endif