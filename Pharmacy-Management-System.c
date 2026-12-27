#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define LOADFACTOR .7
#define MAX 250


typedef struct //struct for data
{
    char name[MAX];
    char active_ingredient[MAX];
    char category[MAX];
    char indication[MAX];
    char expiry_date[MAX];
    int count;
    char company[MAX];

} medicine;


struct node
{
    struct node *left;
    medicine medicine_leaf;
    struct node *right;
    int height;
};
struct node2
{
    medicine medicine;
    int condition ; //0->empty  1->occupied  2->deleted
    int collision;
};

FILE *pharmacy_file;
struct node *tree=NULL; ///tree root
struct node2 **Hash_Table;
int Hash_Table_Linear_Size;
int Number_Collisions_Linear=0;

struct node *Make_Empty(struct node *T)//will make the tree empty
{
    if(T != NULL )
    {
        Make_Empty(T->left);//recursion to traverse the tree
        Make_Empty(T->right);
        free(T);
    }
    return NULL;
};
int Height(struct node *P ) //returns the height of the node
{
    if( P == NULL )
        return -1;
    else
        return P->height;
}

int Max( int Lhs, int Rhs )//compares between two numbers
{
    return Lhs > Rhs ? Lhs : Rhs;//if lhs>rhs , return lhs, else return rhs.. ///linux syntax.
}

struct node *Single_rotate_left(struct node *k2)//rotations for insert function
{
    struct node *k1;

    k1=k2->left;
    k2->left=k1->right;
    k1->right=k2;

    k2->height=Max(Height(k2->left),Height(k2->right))+1;//this to change the hight after inserstion
    k1->height=Max(Height(k1->left),Height(k1->right))+1;

    return k1;

};

struct node *single_rotate_right(struct node *k1)
{
    struct node *k2;

    k2=k1->right;
    k1->right=k2->left;
    k2->left=k1;


    k1->height=Max(Height(k1->left),Height(k1->right))+1;
    k2->height=Max(Height(k2->right),k1->height)+1;

    return k2;
};

struct node *Double_rotate_left(struct node *k3)
{
    k3->left=single_rotate_right(k3->left); //rotate k1-k2

    return Single_rotate_left(k3); //rotat k3-k2
};

struct node *Double_rotate_right(struct node *k1)
{
    k1->right=Single_rotate_left(k1->right);//rotate k3-k2

    return single_rotate_right(k1); //rotate k1-k2
};

int getBalance(struct node *N) //returns the balance of a node
{
    if(N==NULL)
        return 0;
    return Height(N->left) - Height(N->right);
}

struct node *Find_min(struct node *T)//returns the most left node,MIN
{
    if(T==NULL)
        return NULL;
    else if (T->left==NULL)
        return T;
    else
        return Find_min(T->left);
};

struct node *Find_max(struct node *T)//return the most right node,MAX
{
    if(T==NULL)
        return NULL;
    else if (T->right==NULL)
        return T;
    else
        return Find_max(T->right);
};

struct node *Insert(medicine data,struct node *T)//insert function
{
    if(T==NULL)//create the tree
    {
        T=(struct node *)malloc(sizeof(struct node));
        if(T==NULL) printf("Out of Space"); //after malloc'ing if its still null, then no space available;
        else
        {
            T->medicine_leaf=data;
            T->height=0;
            T->left=NULL;
            T->right=NULL;
        }
    }
    else if ((strcmp(data.name,T->medicine_leaf.name))==-1)//go to left data is less than the root.
    {
        T->left=Insert(data,T->left);
        if((Height(T->left)-Height(T->right))==2)
        {
            if((strcmp(data.name,T->left->medicine_leaf.name))==-1)
                T=Single_rotate_left(T);
            else
                T=Double_rotate_left(T);
        }
    }
    else if ((strcmp(data.name,T->medicine_leaf.name))==1)//go to left data is less than the root.
    {
        T->right=Insert(data,T->right);
        if((Height(T->right)-Height(T->left))==2)
        {
            if((strcmp(data.name,T->right->medicine_leaf.name))==-1)
                T=single_rotate_right(T);
            else
                T=Double_rotate_right(T);
        }
    }

    T->height=Max(Height(T->left),Height(T->right))+1;
    return T;
};

void Display_in_order(struct node *T)//displaying medicine in inorder way
{
    if(T != NULL)
    {

        Display_in_order(T->left);
        printf("%s-%s-%s-%s-%s-%d-%s\n",T->medicine_leaf.name,T->medicine_leaf.active_ingredient,T->medicine_leaf.category,T->medicine_leaf.indication,T->medicine_leaf.expiry_date,T->medicine_leaf.count,T->medicine_leaf.company);
        Display_in_order(T->right);
    }
}


struct node *Find(char data[],struct node *T)//traverse the tree till it finds a  node that has a name =data;
{
    if(T==NULL)
        return NULL;
    if((strcmp(data,T->medicine_leaf.name))==-1)
        return Find(data,T->left);
    else if ((strcmp(data,T->medicine_leaf.name))==1)
        return Find(data,T->right);
    else
        return T;

};

void Display_in_order_category(char data[],struct node *T)//displaying the medicines which are in the given category
{
    if(T != NULL)
    {

        Display_in_order_category(data,T->left);
        if(strcmp(T->medicine_leaf.category,data)==0)
        {
            if(T->medicine_leaf.count==0) printf("%s ->OUT OF STOCK\n",T->medicine_leaf.name);
            else printf("%s ->AVAILABLE\n",T->medicine_leaf.name);

        }
        Display_in_order_category(data,T->right);

    }
}
void Display_in_order_indication(char data[],struct node *T)//displaying the medicines which are in the given indication
{
    if(T != NULL)
    {
        Display_in_order_indication(data,T->left);
        if(strcmp(T->medicine_leaf.indication,data)==0)
        {
            if(T->medicine_leaf.count==0) printf("%s ->OUT OF STOCK\n",T->medicine_leaf.name);
            else printf("%s ->AVAILABLE\n",T->medicine_leaf.name);

        }
        Display_in_order_indication(data,T->right);

    }
}

struct node *Right_Rotate(struct node *y)//rotation for delete only.
{
    struct node *x = y->left;
    struct node *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = Max(Height(y->left), Height(y->right))+1;
    x->height = Max(Height(x->left), Height(x->right))+1;

    // Return new root
    return x;
}

struct node *Left_Rotate(struct node *x)//for delete only.
{
    struct node *y = x->right;
    struct node *T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    //  Update heights
    x->height = Max(Height(x->left), Height(x->right))+1;
    y->height = Max(Height(y->left), Height(y->right))+1;

    // Return new root
    return y;
}

struct node *Delete(struct node *T,char key[])//delete node that has the same name given by user.
{
    if(T==NULL)
        return T;

    if(strcmp(key,T->medicine_leaf.name)==-1) //the key is less than the root
        T->left=Delete(T->left,key);
    else if(strcmp(key,T->medicine_leaf.name)==1)//the key is grater than the root
        T->right=Delete(T->right,key);
    else
    {
        if((T->left==NULL) || (T->right==NULL)) //one child or no children
        {
            struct node *temp=T->left ? T->left :T->right; //if T->left == null , then take T->right.. '''unixxxx

            //no children
            if(temp==NULL)
            {
                temp=T;
                T=NULL;
            }
            else //one child
                *T=*temp;

            free(temp);
        }
        else
        {
            struct node *temp=Find_min(T->right);
            strcpy(T->medicine_leaf.name,temp->medicine_leaf.name);
            T->right=Delete(T->right,temp->medicine_leaf.name);
        }

    }

    if(T==NULL)
        return T;

    T->height=1+ Max(Height(T->left),Height(T->right));

    int balance= getBalance(T);

    //left -left
    if(balance>1 && getBalance(T->left)>=0)
    {
        return Right_Rotate(T);
    }

    //left - right
    if(balance >1 && getBalance(T->left)<0)
    {
        T->left=Left_Rotate(T->left);
        return Right_Rotate(T);
    }
    //right-right
    if(balance <-1 && getBalance(T->right)<= 0)
    {
        return Left_Rotate(T);
    }

    //right-left
    if(balance < -1 && getBalance(T->right)>0)
    {
        T->right=Right_Rotate(T->right);
        return Left_Rotate(T);
    }
    return T;
};

void Delete_company(char data[],struct node *T)
{
    if(T != NULL)
    {

        Delete_company(data,T->left);
        if(strcasecmp(T->medicine_leaf.company,data)==0)
        {
            tree= Delete(tree,T->medicine_leaf.name);
        }
        Delete_company(data,T->right);
    }

}

void Display_in_order_file(struct node *T,FILE *f)//to print in file
{
    if(T != NULL)
    {
        Display_in_order_file(T->left,f);
        fprintf(f,"%s:%s:%s:%s:%s:%d:%s\n",T->medicine_leaf.name,T->medicine_leaf.active_ingredient,T->medicine_leaf.category,T->medicine_leaf.indication,T->medicine_leaf.expiry_date,T->medicine_leaf.count,T->medicine_leaf.company);
        Display_in_order_file(T->right,f);
    }
}

///***///***///***///***///***///***///***//***?//**?//**/ HASH
int Count_Nodes(char filename[])
{

    FILE *fp;
    int count = 0;
    char c;
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Could not open file %s", filename);
        return 0;
    }
    for (c = getc(fp); c != EOF; c = getc(fp))
        if (c == '\n')
            count = count + 1;
    return count+1;
}

int iSPrime(int x)
{

    for (int i = 2; i * i <= x; i++)
    {
        if (x % i == 0)
            return 0;
    }
    return 1;
}

int Find_size(int x)
{
    for (int i = 2 * x;; i++)
    {
        if (iSPrime(i))
            return i;
    }
}

void create_Hash_Table_Linear()
{
    if(Count_Nodes("Pharmacy.txt")>0)
    {
        Hash_Table_Linear_Size=Find_size(Count_Nodes("Pharmacy.txt"));
        Hash_Table=(struct node2 **)calloc((Hash_Table_Linear_Size),sizeof(struct node2*)); /* To allocate the size of the table  *node Number X size of node = size of table**/

        for(int i=0; i < Hash_Table_Linear_Size ; i++)
        {
            Hash_Table[i]=malloc(sizeof(struct node2));
            Hash_Table[i]->condition=0;  /*Making the condition for every node equals 0 ,hence empty */
        }
    }
}


int String_Hashing(char *x,int Table_size)
{
    long value=0;
    while(*x !='\0')
    {
        value=(value << 5) + *(x++);
    }

    // return abs(value % Hash_Table_Linear_Size); ///it will not matter if we take the mod of the hash value.
    return abs(value);
}
int Spots_aquaried(struct node2 **Hash_Table,int size)
{
    int counter=0;
    for(int i=0; i<size; i++)

        if(Hash_Table[i]->condition==1)
            counter++;

    return counter;
}

void Insert_linear(medicine medicine_info)///linear
{
    int counter;
    int LinearIndex;

    char first3[25];

    memcpy(first3,medicine_info.name,3);

    int key=String_Hashing(first3,Hash_Table_Linear_Size);
    int ind=(key % Hash_Table_Linear_Size);
    if(Hash_Table[ind]->condition==0) //else collission
    {
        LinearIndex=ind;
        counter=0;
    }
    else
    {

        int i=1;
        int next=(key + i) % Hash_Table_Linear_Size;
        counter=1;

        while(Hash_Table[next]->condition!=0) // if its not empty, then collossion will occur , hence loop the while
        {
            counter++;
            i++;
            next=(key +i) % Hash_Table_Linear_Size;
        }
        Number_Collisions_Linear=Number_Collisions_Linear+i;

        LinearIndex=next;

    }
    //after getting the first empty spot -> then  change the info of it and its condition


    Hash_Table[LinearIndex]->medicine=medicine_info;

    Hash_Table[LinearIndex]->condition=1;

    Hash_Table[LinearIndex]->collision=counter;



    ///*//**//***///****REHASHHHHHHHHHH
    if(Spots_aquaried(Hash_Table,Hash_Table_Linear_Size) >(LOADFACTOR * Hash_Table_Linear_Size))
    {
        Number_Collisions_Linear=0;
        int tempsize=Hash_Table_Linear_Size;
        int indexesNEW=Spots_aquaried(Hash_Table,Hash_Table_Linear_Size);
        medicine newTable[indexesNEW];
        int j=0;

        for(int i=0; i<tempsize; i++)
        {
            if(Hash_Table[i]->condition==1)
            {
                newTable[j]=Hash_Table[i]->medicine;
                j++;
            }
            Hash_Table[i]=NULL;
            free(Hash_Table[i]);
        }
        Hash_Table_Linear_Size=Find_size(tempsize);
        Hash_Table=calloc((Hash_Table_Linear_Size),sizeof(struct node2*));

        for(int i=0; i<Hash_Table_Linear_Size; i++)
        {
            Hash_Table[i]=malloc(sizeof(struct node2));
            Hash_Table[i]->condition=0;
        }

        for(int i=0; i<indexesNEW; i++) //for loop to traverse the copied table * has old size*
        {
            Insert_linear(newTable[i]);
        }
    }


}

int Find_index_linear(char name[])
{
    char first3[25];
    memcpy(first3,name,3);
    int key=String_Hashing(first3,Hash_Table_Linear_Size);
    int i=0; //will be comparing from the first occurance of collission

    int newIndex=(key+i)% Hash_Table_Linear_Size;

    while(strcasecmp(name,Hash_Table[newIndex]->medicine.name)!=0) //not case sensetive
    {
        i++;
        newIndex=(key+i)% Hash_Table_Linear_Size;
        if(Hash_Table[newIndex]->condition==0) //the next is  empty then no such name.
            return -1;
    }
    if(Hash_Table[newIndex]->condition==1)
        return newIndex;
    else
        return -1;
}




int main()
{
    FILE *medicine_file;
    medicine_file=fopen("Meds.txt","r");

    tree=Make_Empty(tree);

    ///variables
    medicine tempmed_tree;
    char dummy;
    char cat[MAX];
    char ind[MAX];
    int flag=0;
    char name[MAX];
    struct node *tempt;
    medicine mtest;
    char comp[MAX];
    char disease[MAX];
    int choice_hash;
    medicine temphash;

    while(1)
    {
        printf("1. Read the file Meds.txt file and create the tree\n");
        printf("2. Insert a new medicine from the user with all its associated information..\n");
        printf("3. Find a medicine and give the user the option to update its information (if found). Update the quantity of a given medicine.\n");
        printf("4. List the medicines in the tree in alphabetical order with their associated information.\n");
        printf("5. List all medicines of same category (i.e., anti-inflammatory) and specify if available or not.\n");
        printf("6. List all medicines that treat a specific disease and specify if available or not.\n");
        printf("7. Delete a medicine from the tree.\n");
        printf("8. Delete all medicines from a specific company.\n");
        printf("9. Save all information to a file called Pharmacy.txt.\n");
        printf("10.Go To Hash Menu\n");

        int choice_tree;
        printf("Please Enter Your Choice: ");
        scanf("%d",&choice_tree);

        switch(choice_tree)
        {
        case 1:
            system("cls");
            if(!medicine_file) printf("Error-File not Found");//checks if the file exists or not.

            char med_info[5000];

            while(!feof(medicine_file))
            {
                medicine temp_med;

                fgets(med_info,500,medicine_file);

                int *cutter=strtok(med_info,":"); //reading the medicine name
                strcpy(temp_med.name,cutter);

                cutter=strtok(NULL,":");//reading the active ing;
                strcpy(temp_med.active_ingredient,cutter);

                cutter=strtok(NULL,":"); //reading the category
                strcpy(temp_med.category,cutter);

                cutter=strtok(NULL,":");//reading the indication
                strcpy(temp_med.indication,cutter);

                cutter=strtok(NULL,":"); //reading the expiry date
                strcpy(temp_med.expiry_date,cutter);

                cutter=strtok(NULL,":"); //reading the count
                temp_med.count=atoi(cutter);

                cutter=strtok(NULL,":\n");//reading the company
                strcpy(temp_med.company,cutter);

                tree=Insert(temp_med,tree);

            }
            printf("File Loaded,Data Inserted!\n");

            break;
        case 2:
            system("cls");
            printf("Enter the Name: ");
            scanf("%c",&dummy);
            gets(tempmed_tree.name);

            printf("Enter Activate ingredient: ");
            //scanf("%c",&dummy);
            gets(tempmed_tree.active_ingredient);

            printf("Enter Category: ");
            //scanf("%c",&dummy);
            gets(tempmed_tree.category);

            printf("Enter Indication: ',' between each one of them ");
            //scanf("%c",&dummy);
            gets(tempmed_tree.indication);

            printf("Enter Ex-Date: ");
            //scanf("%c",&dummy);
            gets(tempmed_tree.expiry_date);

            printf("Enter Count: ");
            scanf("%d",&tempmed_tree.count);

            printf("Enter Company: ");
            scanf("%c",&dummy);
            gets(tempmed_tree.company);

            tree=Insert(tempmed_tree,tree);
            printf("Medicine Added!\n");
            break;

        case 3:
            system("cls");
            printf("Please enter the name of the Medicine: ");
            scanf("%c",&dummy);
            gets(name);

            tempt=Find(name,tree);

            if(tempt!=NULL)
            {
                int update_choice;
                int flag;
                printf("%s-%s-%s-%s-%s-%d-%s\n",tempt->medicine_leaf.name,tempt->medicine_leaf.active_ingredient,tempt->medicine_leaf.category,tempt->medicine_leaf.indication,tempt->medicine_leaf.expiry_date,tempt->medicine_leaf.count,tempt->medicine_leaf.company);
                while(1)
                {
                    printf("Medicine Found, Hence Choose what u want to update:\n");
                    printf("1. Medicine Name \n");
                    printf("2. active ingredient\n");
                    printf("3. category \n");
                    printf("4. indication\n");
                    printf("5. expiry date\n");
                    printf("6. Count\n");
                    printf("7. Company\n");
                    printf("8. Return to main Menu\n");
                    printf("Enter your choice: ");
                    scanf("%d",&update_choice);

                    switch(update_choice)
                    {
                    case 1:
                        ///delete then insert again

                        mtest=tempt->medicine_leaf;
                        tree=Delete(tree,tempt->medicine_leaf.name);

                        printf("Enter A new Name: ");
                        scanf("%c",&dummy);

                        gets(name);

                        while(Find(name,tree)!=NULL)
                        {
                            printf("Name Already Exists- ReEnter again: ");
                            gets(name);
                        }

                        strcpy(mtest.name,name);

                        tree=Insert(mtest,tree);
                        printf("updated!\n");

                        flag=0;
                        break;
                    case 2:
                        printf("Enter Activate ingredient: ");
                        scanf("%c",&dummy);
                        gets(tempt->medicine_leaf.active_ingredient);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 3:
                        printf("Enter category: ");
                        scanf("%c",&dummy);
                        gets(tempt->medicine_leaf.category);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 4:
                        printf("Enter Indication: ");
                        scanf("%c",&dummy);
                        gets(tempt->medicine_leaf.indication);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 5:
                        printf("Enter Exp-Date: ");
                        scanf("%c",&dummy);
                        gets(tempt->medicine_leaf.expiry_date);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 6:
                        printf("Enter Count: ");
                        scanf("%d",&tempt->medicine_leaf.count);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 7:
                        printf("Enter Company: ");
                        scanf("%c",&dummy);
                        gets(tempt->medicine_leaf.company);
                        printf("updated!\n");
                        flag=0;
                        break;
                    case 8:
                        flag=1;
                        break;
                    default:
                        printf("Wrong Choice-ReEnter again!\n");
                    }
                    if(flag==1)
                    {
                        system("cls");
                        break;
                    }

                }

            }
            else printf("Medicine Not Found!\n");
            tempt=NULL;
            break;

        case 4:
            system("cls");
            Display_in_order(tree);
            break;

        case 5:
            system("cls");
            printf("Enter a category: ");
            scanf("%c",&dummy);

            Display_in_order_category(gets(cat),tree);
            break;

        case 6:
            system("cls");
            printf("Enter the diseases you have: ");
            scanf("%c",&dummy);

            Display_in_order_indication(gets(ind),tree);


            break;

        case 7:
            system("cls");
            printf("Enter a name to delete:");
            scanf("%c",&dummy);

            if(Find(gets(name),tree) !=NULL)
                printf("Deleted Successfully!\n");
            else
                printf("There is no such a medicine!\n");

            tree=Delete(tree,name);
            break;

        case 8:
            system("cls");
            printf("Enter A company to be Deleted:");
            scanf("%c",&dummy);

            Delete_company(gets(comp),tree);
            break;

        case 9:
            system("cls");
            fclose(medicine_file);
            pharmacy_file=fopen("Pharmacy.txt","w");
            Display_in_order_file(tree,pharmacy_file);
            fclose(pharmacy_file);
            printf("Data Saved!\n");
            break;

        case 10:
            system("cls");
            create_Hash_Table_Linear();
            fclose(pharmacy_file);
            pharmacy_file=fopen("Pharmacy.txt","r");
            char medicine_info[MAX];

            ///
            pharmacy_file=fopen("Pharmacy.txt","r");

            while(!feof(pharmacy_file))
            {
                medicine temp;

                fgets(medicine_info,500,pharmacy_file);

                int *cutter=strtok(medicine_info,":"); //reading the medicine name
                strcpy(temp.name,cutter);

                cutter=strtok(NULL,":");//reading the active ing;
                strcpy(temp.active_ingredient,cutter);

                cutter=strtok(NULL,":"); //reading the category
                strcpy(temp.category,cutter);

                cutter=strtok(NULL,":");//reading the indication
                strcpy(temp.indication,cutter);

                cutter=strtok(NULL,":"); //reading the expiry date
                strcpy(temp.expiry_date,cutter);

                cutter=strtok(NULL,":"); //reading the count
                temp.count=atoi(cutter);

                cutter=strtok(NULL,":\n");//reading the company
                strcpy(temp.company,cutter);

                Insert_linear(temp);
            }

            while(1)
            {
                printf("1. Print hashed table (i.e., print the entire table to the screen including empty spots). \n");
                printf("2. Print the size of hash table. \n");
                printf("3. Print the used hash function. \n");
                printf("4. Insert a new record into the hash table. \n");
                printf("5. Search for a specific medicine and print the number of collisions to reach the medicine (if there are any collisions). \n");
                printf("6. Delete a specific record.\n");
                printf("7. Save the data back to the file Pharmacy.txt. \n");

                printf("Enter Your choice: ");
                scanf("%d",&choice_hash);
                printf("Hi");

                switch(choice_hash)
                {
                case 1:
                    system("cls");
                    printf("\n");
                    printf("------------------------------------------------------------------------------------------------------------------------\n");
                    printf("Name\t\t  Active ingredient\t\tCategory\t\tExpiry Date\t\tCount\t\tCompany\n");
                    printf("------------------------------------------------------------------------------------------------------------------------\n");

                    for (int index=0; index<Hash_Table_Linear_Size; index++)
                    {
                        if(Hash_Table[index]->condition==2)
                            printf("\t\t****************************************Deleted Spot****************************************\n\n");
                        else if(Hash_Table[index]->condition==0)
                            printf("\t\t****************************************Empty Spot******************************************\n\n");
                        else
                            printf("%-10s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%s\n",Hash_Table[index]->medicine.name,Hash_Table[index]->medicine.active_ingredient,Hash_Table[index]->medicine.category,Hash_Table[index]->medicine.expiry_date,Hash_Table[index]->medicine.count,Hash_Table[index]->medicine.company);
                    }

                    break;
                case 2:
                    system("cls");
                    printf("The Size of the Hash table : %d\nLoadFactor = 0.70\n",Hash_Table_Linear_Size);
                    break;
                case 3:
                    system("cls");
                    printf("The equation used:\n (key+i) MOD %d\n",Hash_Table_Linear_Size);
                    break;
                case 4:
                    system("cls");
                    printf("Enter the Name:\n");
                    scanf("%c",&dummy);
                    gets(temphash.name);

                    printf("Enter the Active Ingrediant:\n");
                    scanf("%c",&dummy);
                    gets(temphash.active_ingredient);

                    printf("Enter the Category:\n");
                    scanf("%c",&dummy);
                    gets(temphash.category);

                    printf("Enter the indication:\n");
                    scanf("%c",&dummy);
                    gets(temphash.indication);

                    printf("Enter the Expirey date:\n");
                    scanf("%c",&dummy);
                    gets(temphash.expiry_date);

                    printf("Enter the company:\n");
                    scanf("%c",&dummy);
                    gets(temphash.company);

                    printf("Enter the count:\n");
                    scanf("%d",&temphash.count);

                    Insert_linear(temphash);

                    break;

                case 5:
                    system("cls");
                    printf("Enter The medicine name:\n");
                    scanf("%c",&dummy);
                    char namee[MAX];
                    gets(namee);

                    int index=Find_index_linear(namee);

                    if(index==-1)
                        printf("Medicine not found!\n");
                    else
                    {
                        system("cls");
                        printf("(%s) found at index :(%d) and number of collision to reach it: %d\n",Hash_Table[index]->medicine.name,index,Hash_Table[index]->collision);
                        printf("Name:%s\nactive ingredient:%s\ncategory:%s\nindication:%s\nexpiry date:%s\ncount:%d\ncompany:%s\n",Hash_Table[index]->medicine.name,Hash_Table[index]->medicine.active_ingredient,Hash_Table[index]->medicine.category,Hash_Table[index]->medicine.indication,Hash_Table[index]->medicine.expiry_date,Hash_Table[index]->medicine.count,Hash_Table[index]->medicine.company);

                    }

                    break;
                case 6:
                    system("cls");
                    printf("Enter A medicine to Delete:\n");
                    scanf("%c",&dummy);
                    char nameee[MAX];
                    gets(nameee);

                    int indexx=Find_index_linear(nameee);

                    if(indexx != -1)
                        Hash_Table[indexx]->condition=2;
                    break;

                case 7:
                    fclose(pharmacy_file);
                    pharmacy_file=fopen("Pharmacy.txt","w");

                    for(int i=0; i<Hash_Table_Linear_Size; i++)
                    {
                        if(Hash_Table[i]->condition==1)
                            fprintf(pharmacy_file,"%s:%s:%s:%s:%s:%d:%s\n",Hash_Table[i]->medicine.name,Hash_Table[i]->medicine.active_ingredient,Hash_Table[i]->medicine.category,Hash_Table[i]->medicine.indication,Hash_Table[i]->medicine.expiry_date,Hash_Table[i]->medicine.count,Hash_Table[i]->medicine.company);
                    }

                    fclose(pharmacy_file);
                    printf("\nThanks for ur time!\nData Saved!\n");
                    return;
                    break;
                default:
                    printf("\nWrong Choice Re-Enter!\n");


                }

            }
            break;

        default:
            printf("Wrong Choice- Reneter!\n");
        }
    }

    return 0;
}
