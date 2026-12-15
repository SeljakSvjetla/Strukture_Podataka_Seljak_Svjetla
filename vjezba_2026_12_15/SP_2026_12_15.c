#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct tree* branch;
struct tree {
	int value;
	branch left;
	branch right;
};

branch newBranch(branch, int);
int treeReplace(branch);
void treeDelete(branch);
void treeInOrder(branch, FILE*);

int main(){
    branch root=NULL;

    newBranch(root, 5);
	newBranch(root, 7);
	newBranch(root, 8);
	newBranch(root, 11);
	newBranch(root, 1);
	newBranch(root, 4);
	newBranch(root, 2);
	newBranch(root, 3);
	newBranch(root, 7);
	
    treeReplace(root);
	treeDelete(root);
	root = NULL;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
		int value = rand() % (81) + 10;
		root = newBranch(root, value);
	}

    FILE* treeSheet = fopen("./datoteka.txt","w");
	if (!treeSheet) return -1;
    
	fprintf(treeSheet, "Insert Inorder:\n");
	treeInOrder(root,treeSheet);treeReplace(root);
	fprintf(treeSheet, "\nReplace Inorder:\n");
	treeInOrder(root, treeSheet);
	fclose(treeSheet);
    treeDelete(root);

	return 0;
}

branch newBranch(branch root, int value){
    if (root == NULL) {
		root = (branch)malloc(sizeof(struct tree));
		if (!root) return NULL;
		root->value = value;
		root->left = NULL;
		root->right = NULL;
		return root;
	}

	if (value > root->value) root->left = newBranch(root->left, value);
	else if (value < root->value) root->right = newBranch(root->right, value);

	return root;
}

int treeReplace(branch root){
    if (root == NULL) return 0;
    int inMyDaysValue = root->value;
    root->value = treeReplace(root->left) + treeReplace(root->right);
    return root->value + inMyDaysValue;
}

void treeDelete(branch root){
    if (root == NULL) return;	

	treeDelete(root->left);
	treeDelete(root->right);

	free(root);		
}

void treeInOrder(branch root,FILE*file){
    if (root!=NULL) {
		treeInOrder(root->left,file);
		fprintf(file,"%d ",root->value);
		treeInOrder(root->right, file);
	}
}