#include <stdio.h>
#include <string.h>

#define MAXLENGHT 41
#define MAXGAMES 20
#define MAXUSERS 30

struct game
{
    char gameName[MAXLENGHT];
    int score;
};
typedef struct game Game;

struct user
{
    char username[MAXLENGHT];
    int nrOfGames;
    Game usergames[MAXGAMES];
};
typedef struct user User;

void admin(User u[], int *number);
void readFile(User u[], int *number, char fil[]);
void saveFile(User u[], int number, char fil[]);
void addUser(User u[], int *number);
int findIndex(char name[], int number, User u[]);
void removeUser(User u[], int *number);
void printUser(User u[], int number);
void printUserAndRatings(User u[], int number);
void userMenu(User u[], int index);
void printGames(User u[], int index);
void addGames(User u[], int index);
int findGameIndex(char name[], int number, User u);
void sort(User u[], int number);
void searchGame(User u[], int number);
void printSearchedGames(User u[], int number, int index);
void removeGame(User u[], int number);
int search(User u[], int number, char search[], int n);

int main(void)
{
    User users[MAXUSERS];
    int nrOfUsers=0;
    char file[MAXLENGHT];
    int index;
    printf("Welcome to boardgame ratings.\n");
    printf("Which file do you want to use: ");
    scanf("%s%*c", file);
    readFile(users,&nrOfUsers,file);

    char menuChoice[MAXLENGHT];
    while(1)
    {
        printf("Please enter username, admin or quit: ");
        scanf("%s", menuChoice);
        if (strcmp(menuChoice,"admin")==0)
        {
            admin(users, &nrOfUsers);
        }
        else if (strcmp(menuChoice,"quit")==0)
        {
            break;
        }
        else
        {
            if(findIndex(menuChoice,nrOfUsers,users)==-1)
            {
                printf("User does not exist\n");
            }
            else
            {
                index=findIndex(menuChoice,nrOfUsers,users);
                userMenu(users, index);
            }
        }
    }
    saveFile(users,nrOfUsers,file);
    printf("Saving all data to %s\n", file);
    printf("Goodbye!\n");
    return 0;
}

void readFile(User u[], int *number, char fil[])
{
    FILE *op;
    op = fopen(fil, "r");
    if (op!=NULL)
    {
        while (*number<MAXUSERS)
        {
            if (fscanf(op, "%s", u[*number].username)!=1)
            {
                break;
            }
            if (fscanf(op, "%d", &u[*number].nrOfGames)!=1)
            {
                break;
            }
            for (int j=0;j<u[*number].nrOfGames;j++)
            {
                if (fscanf(op, "%s %d", u[*number].usergames[j].gameName, &u[*number].usergames[j].score) != 2)
                {
                    break;
                }
            }
            (*number)++;
        }
        fclose(op);
    }
    else
    {
        printf("Could not open file\n");
    }
}

void saveFile(User u[], int number, char fil[])
{
    FILE *op;
    op = fopen(fil, "w");
    if (op!=NULL)
    {
        for (int i=0;i<number;i++)
        {
            fprintf(op, "%s\n", u[i].username); 
            fprintf(op, "%d\n", u[i].nrOfGames); 
            for (int j=0;j<u[i].nrOfGames;j++)
            {
                fprintf(op, "%s %d\n", u[i].usergames[j].gameName, u[i].usergames[j].score); 
            }
        }
        fclose(op);
    }
    else
    {
        printf("Could not open file\n");
    }
}

void userMenu(User u[], int index)
{
    int userChoice;
    while(1)
    {
        printf("%s's boardgames\n", u[index].username);
        printf("    1) Print games\n");
        printf("    2) Add games\n");
        printf("    3) Search games\n");
        printf("    4) Remove games\n");
        printf("    5) Exit\n");
        printf("Choose: ");
        scanf("%d", &userChoice);
        if (userChoice==1)
        {
            printGames(u,index);
        }
        else if (userChoice==2)
        {
            addGames(u,index);
        }
        else if (userChoice==3)
        {
            searchGame(u,index);
        }
        else if (userChoice==4)
        {
            removeGame(u,index);
        }
        else if (userChoice==5)
        {
            break;
        }
        else
        {
            printf("Wrong input\n");
        }
    }
}

void printGames(User u[], int index)
{
    if(u[index].nrOfGames==0)
    {
        printf("No games registered\n");
    }
    else
    {
        for(int i=0;i<u[index].nrOfGames;i++)
        {
            printf("      %s       %d\n", u[index].usergames[i].gameName, u[index].usergames[i].score); 
        }
    }
}

void addGames(User u[], int index)
{
    char name[MAXLENGHT]="Empty";
    int scoreChoice=0;
    while(strcmp(name,"q")!=0)
    {
        printf("Register new boardgame (q to quit): ");
        scanf(" %s", name);
        if(strcmp(name,"q")==0)
        {
            break;
        }
        if(findGameIndex(name, u[index].nrOfGames, u[index])!=-1)
        {
            printf("Boardgame alredy added.\n");
        }
        if(u[index].nrOfGames>=MAXGAMES)
        {
            printf("Your game register is full!\n");
        }
        else if(findGameIndex(name, u[index].nrOfGames, u[index])==-1)
        {
            do
            {
                printf("Rating (1-10): ");
                scanf("%d", &scoreChoice);
                if(scoreChoice>10 ||  scoreChoice<1)
                {
                    printf("Illegal value!\n");
                }
            }while(scoreChoice>10 ||  scoreChoice<1);
            
            strcpy(u[index].usergames[u[index].nrOfGames].gameName, name);
            u[index].usergames[u[index].nrOfGames].score=scoreChoice;
            u[index].nrOfGames++;
        }
    }
}

void admin(User u[], int *number)
{
    int adminChoice;
    while(1)
    {
        printf("Administration:\n");
        printf("    1) Add user\n");
        printf("    2) Remove user\n");
        printf("    3) Print all users\n");
        printf("    4) Print all users and all their ratings\n");
        printf("    5) Exit\n");
        printf("Choose: ");
        scanf("%d", &adminChoice);
        if (adminChoice==1)
        {
            addUser(u, number);
        }
        else if (adminChoice==2)
        {
            removeUser(u, number);
        }
        else if (adminChoice==3)
        {
            printUser(u, *number);
        }
        else if (adminChoice==4)
        {
            printUserAndRatings(u, *number);
        }
        else if (adminChoice==5)
        {
            break;
        }
        else
        {
            printf("Wrong input\n");
        }
    }
}

void printUser(User u[], int number)
{
    if(number==0)
    {
        printf("No users registered\n");
    }
    else
    {
        sort(u,number);
        printf("Users:\n");
        printf("_________________________________\n");
        for(int i=0;i<number;i++)
        {
            printf("%s\n", u[i].username);
        }
    }
}

void printUserAndRatings(User u[], int number)
{
    if(number==0)
    {
        printf("No users registered\n");
    }
    else
    {
        sort(u,number);
        printf("Users:\n");
        printf("_________________________________\n");
        for(int i=0;i<number;i++)
        {
            printf("%s\n", u[i].username);
            if(u[i].nrOfGames==0)
            {
                printf("         No games registrered\n");
            }
            else
            {
                for(int j=0;j<u[i].nrOfGames;j++)
                {
                    printf("            %s %-25d\n", u[i].usergames[j].gameName, u[i].usergames[j].score); 
                }
            }
        }
    }
}

void searchGame(User u[], int number)
{
    char Usersearch[MAXLENGHT]="Empty";
    if(u[number].nrOfGames==0)
    {
        printf("No games registered\n");
    }
    while(strcmp(Usersearch,"q")!=0)
    {
        printf("Search (q to quit): ");
        scanf("%s", Usersearch);
        if(strcmp(Usersearch,"q")==0)
        {
            break;
        }
        else
        {
           int printOut=search(u,number,Usersearch, 1);
        }
    }
}

void printSearchedGames(User u[], int number, int index)
{
    printf("%s    %d\n", u[number].usergames[index].gameName, u[number].usergames[index].score);
}

void removeGame(User u[], int number)
{
    char warningChoice;
    char Usersearch[MAXLENGHT]="Empty";
    if(u[number].nrOfGames==0)
    {
        printf("No games registered\n");
    }
    while(1)
    {  
        int printedGames=0;
        printf("Search game to remove (q to quit): ");
        scanf("%s%*c", Usersearch);
        if(strcmp(Usersearch,"q")==0)                    
        {
            break;
        }
        else
        {
            printedGames=search(u,number,Usersearch, 1);
            if(printedGames>1 || printedGames<1)
            {
                printf("You did not find one unique boardgame.\n");
            }
            else if(printedGames==1)
            {
                printf("Do you still want to remove this game (y/n)? ");
                scanf("%c", &warningChoice);
                if(warningChoice=='n')
                {
                    continue;
                }
                else
                {
                    printedGames=search(u,number,Usersearch, 2);
                    u[number].nrOfGames--;
                } 
                
            }
        }
    }
}

void addUser(User u[], int *number)
{
    char name[MAXLENGHT]="Empty";
    while(strcmp(name,"q")!=0)
    {
        printf("Register new user (q to quit): ");
        scanf("%s", name);
        if(strcmp(name,"q")==0)
        {
            break;
        }
        if(findIndex(name, *number, u)!=-1)
        {
            printf("User name exist! Please choose another.\n");
        }
        if((*number)>=MAXUSERS)
        {
            printf("The register is full!\n");
        }
        else if(findIndex(name, *number, u)==-1)
        {
            strcpy(u[*number].username,name);
            u[*number].nrOfGames=0;
            for (int i=0;i<MAXGAMES;i++)
            {
                strcpy(u[*number].usergames[i].gameName, "Empty");
                u[*number].usergames[i].score=0;
            }
            (*number)++;
        }
    }
}

void removeUser(User u[], int *number)
{
    char name[MAXLENGHT];
    char warningChoice;

    while(strcmp(name,"q")!=0)
    {
        if((*number)==0)
        {
            printf("No users to remove.\n");
            break;
        }  
        printf("Remove user (q to quit): ");
        scanf("%s%*c", name);
        if(strcmp(name,"q")==0)                    
        {
            break;
        }
        if(findIndex(name,(*number),u)==-1)
        {
            printf("User does not exist! Please choose another.\n");
        }
        else
        {
            if(u[findIndex(name,(*number),u)].nrOfGames!=0)
            {
                printf("Warning: User has rated games.\n");
                printf("Do you still want to remove %s (y/n)? ",u[findIndex(name,(*number),u)].username);
                scanf("%c", &warningChoice);
                if(warningChoice=='n')
                {
                    continue;
                }
            }
            for (int i=findIndex(name,(*number),u);i<(*number)-1;i++)
            {
                strcpy(u[i].username, u[i+1].username);
                u[i].nrOfGames = u[i+1].nrOfGames;
                for (int j=0;j<MAXGAMES;j++)
                {
                    strcpy(u[i].usergames[j].gameName, u[i+1].usergames[j].gameName);
                    u[i].usergames[j].score = u[i+1].usergames[j].score;
                }
            }
            (*number)--;
            printf("Removed\n");
        }
    }
}

int findIndex(char name[], int number, User u[])
{
    for(int i=0;i<number;i++)
    {
        if(strcmp(name,u[i].username)==0)
        {
            return i;
        }
    }
    return -1;
}

int findGameIndex(char name[], int number, User u)
{
    for(int i=0;i<number;i++)
    {
        if(strcmp(name,u.usergames[i].gameName)==0)
        {
            return i;
        }
    }
    return -1;
}

void sort(User u[], int number)
{
    for (int i=0;i<number-1;i++)
    {
        for (int j=0;j<number-1-i;j++)
        {
            if (strcmp(u[j].username, u[j+1].username)>0)
            {
                User temp = u[j];
                u[j] = u[j+1];
                u[j+1] = temp;
            }
        }
    }
}

int search(User u[], int number, char search[], int n)
{
    int printedGames=0;
    for(int i=0;i<u[number].nrOfGames;i++)
    {
        if(strstr(u[number].usergames[i].gameName,search)!=NULL)
        {
            if(n==1)
            {
                printSearchedGames(u,number,i);
                printedGames++;
            }
            else if(n==2)
            {
                for (int j=i;j<u[number].nrOfGames-1;j++)
                {
                    strcpy(u[number].usergames[j].gameName, u[number].usergames[j+1].gameName);
                    u[number].usergames[j].score = u[number].usergames[j+1].score;
                }
            }
        }
    }
    return printedGames;
}   