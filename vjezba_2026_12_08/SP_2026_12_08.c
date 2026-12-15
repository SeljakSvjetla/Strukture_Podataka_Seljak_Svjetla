#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct tree
{
	int value;
	struct tree *left;
	struct tree *right;
} branch;

branch *newBranch(int);
branch *newLeaf(branch *, int);
bool leafFind(branch *, int);
branch *treeInOrder(branch *);
branch *treePreOrder(branch *);
branch *treePostOrder(branch *);
branch *treeLevelOrder(branch *);
branch *leafDelete(branch *, int);

int main()
{
	branch *root = (branch *)malloc(sizeof(branch));
	root->left = NULL;root->right = NULL;
	root->value = 2;

	newLeaf(root, 5);
	newLeaf(root, 7);
	newLeaf(root, 8);
	newLeaf(root, 11);
	newLeaf(root, 1);
	newLeaf(root, 4);
	newLeaf(root, 2);
	newLeaf(root, 3);
	newLeaf(root, 7);

	printf("Initial values:\n2 5 7 8 11 1 4 2 3 7\n");

	printf("Inorder:\n");
	treeInOrder(root);
	printf("\nPreorder:\n");
	treePreOrder(root);
	printf("\nPostorder:\n");
	treePostOrder(root);
	printf("\nLevelorder:\n");
	treeLevelOrder(root);
	printf("\n");

	int search;
	printf("Enter the element u want to find in the tree: ");
	scanf("%d", &search);
	bool found = leafFind(root, search);
	if (found == false) printf("Element %d has not been found in tree.\n",search);
	else printf("Element %d has been found in tree.\n",search);

	printf("Enter the element u want to delete from the tree: ");
	scanf("%d", &search);
	root=leafDelete(root, search);
	printf("Element %d deleted from tree (no matter was he there before or not).\n", search);

	printf("Inorder:\n");
	treeInOrder(root);
	printf("\nPreorder:\n");
	treePreOrder(root);
	printf("\nPostorder:\n");
	treePostOrder(root);
	printf("\nLevelorder:\n");
	treeLevelOrder(root);
	printf("\n");

	return 0;
}

branch *newBranch(int n)
{
	branch *temp = (branch *)malloc(sizeof(branch));
	temp->value = n;
	temp->left = NULL;
	temp->right = NULL;
	return temp;
}

branch *newLeaf(branch *branch, int n)
{
	if (branch == NULL) return newBranch(n);

	if (n > branch->value) branch->right = newLeaf(branch->right, n);
	else branch->left = newLeaf(branch->left, n);

	return branch;
}

branch *treeInOrder(branch *root)
{
	if (root == NULL) return NULL;

	treeInOrder(root->left);
	printf("%d ", root->value);
	treeInOrder(root->right);
	return root;
}

branch *treePreOrder(branch *root)
{
	if (root == NULL) return NULL;

	printf("%d ", root->value);
	treePreOrder(root->left);
	treePreOrder(root->right);
	return root;
}

branch *treePostOrder(branch *root)
{
	if (root == NULL) return NULL;
	treePostOrder(root->left);
	treePostOrder(root->right);
	printf("%d ", root->value);
	return root;
}

branch *treeLevelOrder(branch *root)
{
	if (root == NULL) return NULL;

	branch *queue[32];
	int start = 0, end = 0;

	queue[end] = root;
	end++;

	while (start < end){
		printf("%d ", queue[start]->value);

		if (queue[start]->left != NULL) queue[end++] = queue[start]->left;
		if (queue[start]->right != NULL) queue[end++] = queue[start]->right;

		start++;
	}

	return root;
}

bool leafFind(branch *branch, int n)
{
	if (branch == NULL) return false;
	if (n == branch->value) return true;

	if (n < branch->value) return leafFind(branch->left, n);
	else return leafFind(branch->right, n);
}

branch *leafDelete(branch *root,int n){
	if (root == NULL) return NULL;

	if (n < root->value) {
        root->left = leafDelete(root->left, n);
    }
    else if (n > root->value) {
        root->right = leafDelete(root->right, n);
    }
	else {
        root->left = leafDelete(root->left, n);

        if (root->left == NULL) {
            branch *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            branch *temp = root->left;
            free(root);
            return temp;
        }

        branch *successor = root->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }
        root->value = successor->value;
        root->right = leafDelete(root->right, successor->value);
    }
	return root;
}