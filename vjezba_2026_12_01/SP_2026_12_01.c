#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory
{
	char *name;
	struct directory *sibling;
	struct directory *children;
	struct directory *parent;
} directory;

int DirLocation(directory *);
int DirCreate(directory *, char *);
int DirList(directory *);
directory *DirSelect(directory *, char *);
directory *DirPrevious(directory *);

int main()
{
	directory *root = (directory *)malloc(sizeof(directory));
	if (root == NULL)
		return 0;

	root->name = "root";
	root->children = NULL;
	root->sibling = NULL;
	root->parent = NULL;

	directory *current = root;

    char command[10];
	char xxx[20];
    printf("Quick command reminder:\n1 - mkdir   2 - cd   3 - cd..   4 - ls   0 - exit");
	do{
        printf("\n");
        DirLocation(current);printf(">");
		scanf("%s", &command);

        if(!strcmp(command,"mkdir")){
            scanf("%s", xxx);
            getchar();
            DirCreate(current, xxx);
        }
        else if(!strcmp(command,"cd")){
            char enterCheck = getchar();
            if (enterCheck == '\n'){
                while(current->parent != NULL){
                    current = DirPrevious(current);
                }
            }
            else{
                ungetc(enterCheck, stdin);
                scanf("%s", xxx);
                getchar();
                current = DirSelect(current, xxx);
            }
        }
        else if(!strcmp(command,"cd..")) current = DirPrevious(current);
        else if(!strcmp(command,"ls")) DirList(current);
        else if(!strcmp(command,"exit")){}
        else{
           printf("Command not recognized\n");
        }

	}while (strcmp(command,"exit"));

	return 1;
}

int DirLocation(directory *location)
{
	if (location == NULL)
		return 1;
	DirLocation(location->parent);
	printf("%s\\", location->name);
	return 1;
}

int DirCreate(directory *location, char *str)
{
	directory *p = location->children;

	directory *temp = (directory *)malloc(sizeof(directory));
	if (temp == NULL)
		return 0;

	temp->sibling = NULL;
	temp->children = NULL;
	temp->name = strdup(str);

	if (p == NULL)
	{	
		location->children = temp;
		temp->parent = location;
		return 1;
	}

	while (p->sibling != NULL)
		p = p->sibling;
	p->sibling = temp;
	temp->parent = location;

	return 1;
}

int DirList(directory *location)
{
	directory *p = location->children;

	while (p != NULL)
	{
		printf("%s\t", p->name);
		p = p->sibling;
	}
	printf("\n");

	return 1;
}

directory *DirSelect(directory *location, char *str)
{
	directory *p = location->children;

	while (p != NULL && strcmp(p->name, str)) p = p->sibling;

	if (p == NULL)
	{
		printf("No such file or directory\n");
		return location;
	}

	return p;
}

directory *DirPrevious(directory *location)
{
	if (location->parent == NULL) return location;
	return location->parent;
}