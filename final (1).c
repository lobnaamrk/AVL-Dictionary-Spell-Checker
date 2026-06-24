#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct node {
 struct node* left, *right;
char word[50];
int height;
} node;
node* newnode (char* x)
{  node*n=malloc(sizeof(node));
    n->left= n->right=NULL;
    strcpy(n->word,x);
    n->height= 1;
return n;
}

int getHeight(node* n) {
      if (n==NULL) {
        return 0;
    } else {
        return n->height;
}}
int getBalance(node* n)  {
    if (n==NULL) {
        return 0;
    } else {
        return getHeight(n->left)- getHeight(n->right);
    }
}
int max(int a, int b) {
    if (a> b) {
return a;
    } else {
        return b;}
}


 node* rightRotate(node* y) {
    node* x= y->left;
    node* T2= x->right;
    x->right= y;
    y->left= T2;
    y->height= max(getHeight(y->left),getHeight(y->right)) +1;
    x->height= max(getHeight(x->left),getHeight(x->right)) +1;

    return x;}


node* leftRotate(node* x) {
    node* y= x->right;
    node* T2= y->left;
    y->left= x;
    x->right= T2;
    x->height= max(getHeight(x->left),getHeight(x->right)) +1;
    y->height= max(getHeight(y->left),getHeight(y->right)) +1;

    return y;}



node* search(node* root, char* word, node** lastNode)
{
    node* current = root;
    *lastNode = NULL;

    while (current != NULL)
    {
        *lastNode = current;

        int cmp = strcasecmp(word, current->word);

        if (cmp == 0)
            return current;

        else if (cmp < 0)
            current = current->left;

        else
            current = current->right;
    }

    return NULL;
}


node* findMax(node* n) {
    if (n==NULL) return NULL;
    while (n->right!=NULL)
    n= n->right;
    return n;
}


node* findMin(node* n) {
    if (n==NULL) return NULL;
    while(n->left!= NULL)
    n= n->left;
    return n;
}

node* inorderPredecessor(node* root, node* target)
{
    if (target== NULL)
        return NULL;
    if (target->left!= NULL)
        return findMax(target->left);
        node* pred= NULL;
        node* current= root;

    while (current!= NULL)
    {
        int cmp =strcasecmp(target->word, current->word);
        if(cmp> 0)
        {
            pred= current;
            current= current->right;
        }
        else if(cmp < 0)
        {
            current= current->left;
        }
        else
        {
            break;
        }
    }

    return pred;
}


node* inorderSuccessor(node* root, node* target)
{
    if (target == NULL)
        return NULL;

    if (target->right != NULL)
        return findMin(target->right);

    node* succ = NULL;
    node* current = root;

    while (current != NULL)
    {
        int cmp = strcasecmp(target->word, current->word);

        if (cmp < 0)
        {
            succ = current;
            current = current->left;
        }
        else if (cmp > 0)
        {
            current = current->right;
        }
        else
        {
            break;
        }
    }

    return succ;
}


node* insert(node* root, char* x) {
    if (root== NULL) return newnode(x);
    int cmp= strcasecmp(x, root->word);
    if (cmp <0)
    root->left= insert(root->left, x);
    else if (cmp> 0)
    root->right= insert(root->right, x);

    else
    return root;
    root->height=1 + max(getHeight(root->left) ,getHeight(root->right));
    int balance= getBalance(root);
    if (balance>1  &&strcasecmp(x ,root->left->word) <0)

return rightRotate(root);
    if (balance<-1 && strcasecmp(x ,root->right->word) >0)
return leftRotate(root);
if (balance>1&& strcasecmp(x ,root->left->word) >0) {
root->left= leftRotate(root->left);
return rightRotate(root); }
    if (balance < -1 && strcasecmp(x, root->right->word) < 0) {
    root->right = rightRotate(root->right);
    return leftRotate(root);
    }
    return root; }




    int calculateHeight(node* root) {
    if (root == NULL) return 0;
    int leftHeight = calculateHeight(root->left);
    int rightHeight = calculateHeight(root->right);

    if (leftHeight > rightHeight) {
    return leftHeight + 1;
} else {
    return rightHeight + 1;
}}



int getSize(node* root) {
    if (root == NULL) return 0;
    return 1 +getSize(root->left) +getSize(root->right);
}


  int main()
{
    node* root = NULL;
    char temp[50];
    char sentence[1000];

    FILE *f = fopen("Dictionary.txt", "r");

    if (!f)
    {
        printf("file not found!\n");
        return 1;
    }

    while (fscanf(f, "%s", temp) != EOF)
    {
        root = insert(root, temp);
    }

    fclose(f);

    printf("Dictionary Loaded Successfully\n");
    printf("Size = %d\n", getSize(root));
    printf("Height = %d\n", calculateHeight(root));


    printf("Enter a sentence: ");

    if (fgets(sentence, sizeof(sentence), stdin) == NULL)
        return 0;


    sentence[strcspn(sentence, "\n")] = 0;


    char* word = strtok(sentence, " ");

    while (word != NULL)
    {
        node* lastNode = NULL;
        node* result = search(root, word, &lastNode);

        if (result != NULL)
        {
            printf("%s : Correct\n", word);
        }
        else
        {
            node* pred = inorderPredecessor(root, lastNode);
            node* succ = inorderSuccessor(root, lastNode);

            printf("%s : Incorrect, Suggestions: ", word);

            // A: Last node reached
            if (lastNode)
                printf("%s ", lastNode->word);

            if (succ)
                printf("%s ", succ->word);

            if (pred)
                printf("%s", pred->word);

            printf("\n");
        }

        word = strtok(NULL, " ");
    }

    printf("\nChecking complete\n");

    return 0;
}

