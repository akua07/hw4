#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here

bool helper(Node* root, int depth, int& depthCounter)
{
    // base case for when it is empty 
    if(root == nullptr){
      return true; 
    }

    //identifying a leaf 
    // if a node doesn't have any children then it is a leaf 
    if(root->left == nullptr && root->right == nullptr) {
      // if this is the first leaf 
      if(depthCounter == -1){
        // set it to the depth 
        depthCounter = depth;
      }
      // check if all leaves have the same depth 
      // if the leaf's depth equal to the first leaf's depth then return true 
      bool sameDepth = depth == depthCounter;
      return sameDepth;
    }

    bool leftCheck = helper(root->left, depth + 1, depthCounter);
    bool rightCheck = helper(root->right, depth + 1, depthCounter);

    return leftCheck && rightCheck;



}


bool equalPaths(Node * root)
{
    // Add your code below

    int depthCounter = -1;
    return helper(root, 0, depthCounter); 
}