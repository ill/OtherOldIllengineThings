// ConsoleApplication1.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"


struct Node {
  Node* left;
  Node* right;
  int value;
};

int FindNumOfCVS(Node* root) {
	int result = 0;

FindNumCVSHelper(root, result, root->value);

return result;
}

bool FindNumCVSHelper(Node * node, int& result, int currValue) {
	//if leaf
    if(!node->left && !node->right) {
	//if not the same value, we’re not a CVS
		if(currValue != node->value) {
			return false;
		}

		return true;
	}

	//if all subtree nodes are the same value as me
	bool leftSame = node->left && FindNumCVSHelper(node->left, result, node->value) || !node->left;
	bool rightSame = node->right && FindNumCVSHelper(node->left, result, node->value) || !node->right;

	if(leftSame && rightSame) {
		result++;

		return currValue == node->value;
	}
	else {
		return false;
	}
}




int _tmain(int argc, _TCHAR* argv[])
{
    Node head;

    head.value = 10;

    Node * node = new Node();
    node->value = 6;

    head.left = node;

    node = new Node();
    node->value = 5;

    node = new Node();
    node->value = 5;

    head.right = node;


	return 0;
}

