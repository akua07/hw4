#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    // Add helper functions here

    // single left rotations
    void slRotation( AVLNode<Key,Value>* y, AVLNode<Key,Value>* x);

    // single right rotation
    void srRotation( AVLNode<Key,Value>* y, AVLNode<Key,Value>* x);

    //balance 
    void balance(AVLNode<Key,Value>* node); 

    //deletion 
    AVLNode<Key,Value>* removeHelper(const Key& key);

    // height 
   int height(AVLNode<Key,Value>* node) const;



};

// added helper function 
template<class Key, class Value>
void AVLTree<Key, Value>::slRotation(AVLNode<Key,Value>* y, AVLNode<Key,Value>* x)
{
    //AVLNode<Key,Value>* leftChild = y->getLeft();
    AVLNode<Key,Value>* parent = x->getParent();

    
    



    // make y as the right child of x 
    x->setRight(y->getLeft());
    if(y->getLeft() !=nullptr){
      y->getLeft()->setParent(x);
    }

    // perform rotation 
    // make x the left child of y and then y move upwards. so now x is underneath
    y->setLeft(x);
    x->setParent(y);
    
         
    y->setParent(parent);


    // if it is a right child 
    if(parent == nullptr){
    // if parent is nullptr, then after rotation y becomes the new root 
      this->root_ = y;
    }
    else if(parent->getLeft()== x){
    // if s was the right child then y is the new right child 
      parent->setLeft(y);
    }
    else{
      parent->setRight(y);
    }

}

// added helper function 
template<class Key, class Value>
void AVLTree<Key, Value>::srRotation( AVLNode<Key,Value>* y, AVLNode<Key,Value>* x)
{


    //AVLNode<Key,Value>* rightChild = y->getRight();
    AVLNode<Key,Value>* parent = x->getParent();

    


    // make y as the right child of x 
    x->setLeft(y->getRight());
    if(y->getRight() !=nullptr){
      y->getRight()->setParent(x);
    }



    // perform rotation 
    // make x the right child of y and then y move upwards. so now x is underneath
    y->setRight(x);
    x->setParent(y);

    y->setParent(parent);
    


    // if it is a left child 
    if(parent == nullptr){
    // if parent is nullptr, then after rotation y becomes the new root 
      this->root_ = y;
    }
    else if(parent->getRight()== x){
    // if x was the left child then y is the new left child 
      parent->setRight(y);
    }
    else{
      parent->setLeft(y);
    } 
    
}


//added helper function 

template<class Key, class Value>
void AVLTree<Key, Value>::balance(AVLNode<Key,Value>* node)
{

  while(node !=nullptr){
    int leftHeight = height(node->getLeft());
    int rightHeight = height(node->getRight());
    node->setBalance(rightHeight-leftHeight);
  

    // if left heavy 
    if(node->getBalance() == -2){
      AVLNode<Key, Value>* leftChild = node->getLeft();
      // left case zig zag 
      if(leftChild->getBalance() > 0 ){

        slRotation(leftChild->getRight(), leftChild);
        // slRotation(leftChild, node);
        leftChild = node->getLeft(); 
      }
      srRotation(leftChild, node);
    }
    // if right heavy 
    else if(node->getBalance() == 2){
      AVLNode<Key, Value>* rightChild = node->getRight();
      // right case zig zig 
      if(rightChild->getBalance() < 0 ){
        srRotation(rightChild->getLeft(), rightChild);
        rightChild = node->getRight();
        //srRotation(rightChild, node);
      }
      slRotation(rightChild, node);
    }
    // move up 
    node = node->getParent();
  }
}


// added function
template<class Key, class Value>
int AVLTree<Key, Value>::height(AVLNode<Key,Value>* node) const
{
  
    // base case
      if(node == nullptr){
      // returns the height of 0 
        return 0;
      }

      if(node->getLeft() == nullptr && node->getRight() == nullptr){
      // returns the height of 1 
        return 1; 
      }

      int leftHeight = height(node->getLeft());
      int rightHeight = height(node->getRight());
      
      return 1 + std::max(leftHeight, rightHeight);



}









/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    // TODO

    // if empty tree then create the root 
    if(this->root_ == nullptr) {
      this->root_ = new AVLNode<Key, Value>(new_item.first, new_item.second, nullptr);
      return; 
    }



    // BST insertion 
    // finds the correct location of the new node 
    AVLNode<Key, Value>* curr = static_cast<AVLNode<Key, Value>*>(this->root_);
    AVLNode<Key, Value>* parent = nullptr; 

    while(curr != nullptr){
      parent = curr;
      if(new_item.first == curr->getKey()){
        curr->setValue(new_item.second);
        return;
      }
      else if(new_item.first < curr->getKey()){
        curr = curr->getLeft();
      }
      else{
        curr = curr->getRight();
      }
    }

    // add new node to its parent 

    AVLNode<Key, Value>* newNode = new AVLNode<Key, Value>(new_item.first, new_item.second, parent);

    if(new_item.first > parent->getKey()){
      parent->setRight(newNode);
    }
    else if(new_item.first < parent->getKey()){
      parent->setLeft(newNode);
    }

    balance(parent);

}




template<class Key, class Value>
AVLNode<Key,Value>* AVLTree<Key,Value>::removeHelper(const Key& key)
{


    AVLNode<Key, Value>* toDelete = static_cast<AVLNode<Key, Value>*>(BinarySearchTree<Key, Value>::internalFind(key));

    // base case 
     if(toDelete == nullptr){
      return nullptr; 
    }



    // swap with predecessor if the node has 2 children 

    if(toDelete->getLeft() && toDelete->getRight()){

      AVLNode<Key, Value>* predecessor = static_cast<AVLNode<Key, Value>*>(BinarySearchTree<Key, Value>::predecessor(toDelete));
      nodeSwap(toDelete,predecessor); 
    }


    AVLNode<Key, Value>* children = static_cast<AVLNode<Key, Value>*>(toDelete->getLeft()); 
    AVLNode<Key, Value>* parent = static_cast<AVLNode<Key, Value>*>(toDelete->getParent());


  
     if(children != nullptr){
      children->setParent(parent);
    }


    // if root has no parent 
    if(parent == nullptr){
      BinarySearchTree<Key, Value>::root_ = children; 
    }
    else if(parent->getLeft() == toDelete) {
      parent->setLeft(children); 
    }
    else{
      parent->setRight(children); 
    }


   

    delete toDelete; 
    return parent; 




}







/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    // TODO

     AVLNode<Key, Value>* rebalance = removeHelper(key);

     if(rebalance != nullptr){
      balance(rebalance); 
     }








}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif