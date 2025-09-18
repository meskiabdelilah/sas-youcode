#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct word {
    char value[200];      
    int occurrence;       
    int length;           
    int positions[200];   
    int CountP;           
};

struct dictionnary {
    struct word words[2000];  
    int CountW;           
    int totalW;           
};

struct text {
    char text[2000];       
    int TotalW;        
};

struct text myText;
struct dictionnary myDict;

void removePunctuation(char text[]) {
    int j = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalnum(text[i]) || text[i] == ' ')
            text[j++] = text[i];
    }
    text[j] = '\0';
}
void minuscules(char text[]) {
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = tolower(text[i]);
}
void analyserTexte() {
    printf("Entre le texte:\n");
    fgets(myText.text, sizeof(myText.text), stdin);
    myText.text[strcspn(myText.text, "\n")] = '\0';

    removePunctuation(myText.text);
    minuscules(myText.text);

    myText.TotalW = 0;
    myDict.CountW = 0;
    myDict.totalW = 0;

    char *token = strtok(myText.text, " ");
    int position = 1;

    while (token != NULL) {
        myText.TotalW++;
        myDict.totalW++;

        int found = 0;
        for (int i = 0; i < myDict.CountW; i++) {
            if (strcmp(myDict.words[i].value, token) == 0) {
                myDict.words[i].occurrence++;
                myDict.words[i].positions[myDict.words[i].CountP++] = position;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(myDict.words[myDict.CountW].value, token);
            myDict.words[myDict.CountW].occurrence = 1;
            myDict.words[myDict.CountW].length = strlen(token);
            myDict.words[myDict.CountW].positions[0] = position;
            myDict.words[myDict.CountW].CountP = 1;
            myDict.CountW++;
        }

        position++;
        token = strtok(NULL, " ");
    }

    printf("Analyse terminee !\n");
}

void afficherMots() {
    if (myDict.CountW == 0) {
        printf("\nAucun mot trouve ! Analysez d'abord un texte.\n");
        return;
    }

    printf("\n==== Liste des mots ====\n");
    printf("Total mots: %d\n", myText.TotalW);
    printf("Mots uniques: %d\n", myDict.CountW);

    for (int i = 0; i < myDict.CountW; i++) {
        printf("Mot: %s | Occurrences: %d | Longueur: %d | Positions: ",
               myDict.words[i].value,
               myDict.words[i].occurrence,
               myDict.words[i].length);
        for (int j = 0; j < myDict.words[i].CountP; j++)
            printf("%d ", myDict.words[i].positions[j]);
        printf("\n");
    }
}

void rechercherMotExact(){
    if (myDict.CountW == 0)
    {
        printf("\nAucun mot trouve! Analyser d'abore un text.\n");
        return;
    }

    char mot[200];
    printf("Entre le mot a rechercher:");
    fgets(mot, sizeof(mot), stdin);
    mot[strcspn(mot, "\n")] = '\0';

    removePunctuation(mot);
    minuscules(mot);

    int found = 0;
    printf("\n==== Resultats de la recherche Exact ====\n");
    for (int  i = 0; i < myDict.CountW; i++)
    {
        if (strcmp(myDict.words[i].value, mot) == 0)
        {
           found =1;
           printf("\n Mot:%s \n", myDict.words[i].value);
           printf(" Occurrences: %d\n", myDict.words[i].occurrence);
           printf("Longueur: %d\n", myDict.words[i].length);
           printf("Position: ");
           for (int j = 0; j < myDict.words[i].CountP; j++)
           {
                printf("%d ", myDict.words[i].positions[j]);
           }
           printf("\n");
        }
    } 
           if (!found)
           {
            printf("Mot non trouve dans le text.\n");
           }   
}
void rechercherMotPartiel(){
    if (myDict.CountW == 0)
    {
        printf("\nAucun mot trouve ! Analyser d'abore un text.\n");
        return;
    }

    char mot[200];
    printf("Entre le mot a rechercher:");
    fgets(mot, sizeof(mot), stdin);
    mot[strcspn(mot, "\n")] = '\0';

    removePunctuation(mot);
    minuscules(mot);

    int found = 0;
    printf("\n==== Resultats de la recherche partielle ====\n");
    for (int  i = 0; i < myDict.CountW; i++)
    {
        if (strstr(myDict.words[i].value, mot) != NULL)
        {
           found =1;
                printf("Mot:%s \n", myDict.words[i].value);           
        }
    } 
           if (!found)
           {
            printf("Mot non trouve dans le text.\n");
           }   
}
void trierLesMots(){
    int choix;

    printf("1: par ordre alphabetique\n");
    printf("2: par frequence\n");
    printf("3: par longueur\n");
    printf("0: par sortie\n");
    scanf("%d", &choix);
    getchar();
    switch (choix)
    {
    case 1:
        for (int  i = 0; i < myDict.CountW - 1; i++)
    {
        for (int  j = 0; j < myDict.CountW - i - 1; j++)
        {
            if (strcmp(myDict.words[j].value, myDict.words[j+1].value) > 0) 
            {
                struct word temp = myDict.words[j];
                myDict.words[j] = myDict.words[j + 1];
                myDict.words[j + 1] = temp;
            }
        } 
    }
    for (int i = 0; i < myDict.CountW; i++)
    {
        printf("%s \n", myDict.words[i].value);
    }
        break;
    case 2:
        for (int  i = 0; i < myDict.CountW - 1; i++)
        {
            for (int j = 0; j < myDict.CountW - i - 1; j++)
            {
                if (myDict.words[j].occurrence < myDict.words[j+1].occurrence)
                {
                    struct word temp = myDict.words[j];
                    myDict.words[j] = myDict.words[j + 1];
                    myDict.words[j + 1] = temp;
                }   
            }
        }
        for (int i = 0; i < myDict.CountW; i++)
        {
            printf("%s (%d fois)\n", myDict.words[i].value, myDict.words[i].occurrence);
        }
        break;
    case 3:
        for (int i = 0; i < myDict.CountW - 1; i++)
        {
            for (int  j = 0; j < myDict.CountW - i - 1; j++)
            {
                if (myDict.words[j].length < myDict.words[j + 1].length)
                {
                    struct word temp = myDict.words[j];
                    myDict.words[j] = myDict.words[j + 1];
                    myDict.words[j +1] = temp;
                }
            }
        }
        for (int i = 0; i < myDict.CountW; i++)
        {
            printf ("%s (%d lettres)\n", myDict.words[i].value, myDict.words[i].length);
        }
        break;
        case 0:
            return;
    default:
        printf("Option invalide !\n");
        break;
    }
}

void statistique(){
    if (myDict.CountW == 0)
    {
        printf("\nAucun mot trouve ! Analysez d'abord un texte.\n");
        return;
    }
    float diversite = ((float)myDict.CountW / myDict.totalW) * 100;
    
    int sommeLongueur = 0;
    for (int  i = 0; i < myDict.CountW; i++)
    {
        sommeLongueur += myDict.words[i].length * myDict.words[i].occurrence;
    }
    float longueurMoyenne = (float)sommeLongueur / myDict.totalW;

    struct word longM = myDict.words[0];
    struct word courtM = myDict.words[0];
    struct word frequent = myDict.words [0];

    for (int  i = 0; i < myDict.CountW; i++)
    {
        if (myDict.words[i].length < courtM.length)
        {
           courtM = myDict.words[i];
        }
        if (myDict.words[i].length > longM.length)
        {
            longM = myDict.words[i];
        }
        if (myDict.words[i].occurrence > frequent.occurrence)
        {
            frequent = myDict.words[i];
        }
    }
    printf("\n=== Statistiques globales ===\n");
    printf("Nombre total mots          :%d\n",myDict. totalW);
    printf("Nombre de mots uniques     :%d\n", myDict.CountW);
    printf("Diversite lexical          :%.2f%%\n", diversite);
    printf("longueur moyenne des mots :%.2f\n", longueurMoyenne);
    printf("Mot le plus long           :%s (%d lettres)\n", longM.value, longM.length);
    printf("Mot le plus court          :%s (%d lettres)\n",courtM.value, courtM.length );
    printf("Mot le frequent            :%s (%d fois)\n", frequent.value, frequent.occurrence);
    printf("===========================\n\n");
}

void analyses(){
    
    int choix;
    printf("1: Palindromes\n");
    printf("2: Anagrammes\n");
    printf("3: Nuage de mots\n");
    printf("0: par sortie\n");
    scanf("%d" , &choix);

    switch (choix)
    {
    case 1:
        if (myDict.CountW == 0)
        {
           printf("\naucun mot a analyser!\n");
           return;
        }
        
        printf("===palindromes trouve ====\n");

        for (int i = 0; i < myDict.CountW; i++)
        {
            int palindrome = 1;
            int len = myDict.words[i].length;
           for (int j = 0; j < len / 2 ; j++)
           {
                if (myDict.words[i].value[j] != myDict.words[i].value[len - j - 1])
                {
                    palindrome = 0;
                    break;
                } 
           }
           
            if (palindrome)
            {
                printf("%s\n", myDict.words[i].value);
            }
        }
        break;
    case 2:
            if (myDict.CountW == 0)
            {
                printf("\nAucun mot a analyser!\n");
                return;
            }
            printf("=== Anagrammes ===\n");
for (int i = 0; i < myDict.CountW - 1; i++) {
    for (int j = i + 1; j < myDict.CountW; j++) {
        if (myDict.words[i].length != myDict.words[j].length)
            continue;

        char temp1[200], temp2[200];
        strcpy(temp1, myDict.words[i].value);
        strcpy(temp2, myDict.words[j].value);

        int len = strlen(temp1);
        for (int a = 0; a < len; a++) {
            for (int b = a + 1; b < len; b++) {
                if (temp1[a] > temp1[b]) {
                    char temp = temp1[a];
                    temp1[a] = temp1[b];
                    temp1[b] = temp;
                }
                if (temp2[a] > temp2[b]) {
                    char temp = temp2[a];
                    temp2[a] = temp2[b];
                    temp2[b] = temp;
                }
            }
        }

        if (strcmp(temp1, temp2) == 0) {
            printf("%s <--> %s\n", myDict.words[i].value, myDict.words[j].value);
        }
    }
}
        break;
    case 3:
            if (myDict.CountW == 0)
            {
                printf("\nAucun mot a analyser!\n");
                return;
            }
                printf("=== Nuage de mots ===\n");
                for (int i = 0; i < myDict.CountW; i++)
                {
                    printf("%s: ", myDict.words[i].value);
                    for (int j = 0; j < myDict.words[i].occurrence; j++)
                    {
                        printf("*");
                    }
                    printf("\n");
                }    
        break;
    default:
        printf("Option invalide !\n");
        break;
    }
}

int main() {
    int running = 1;
    int menu = 0;

    while (running) {
        printf("\n======= Menu =======\n");
        printf("1: Saisir un texte et analyser\n");
        printf("2: Afficher tous les mots\n");
        printf("3: Rechercher un mot exact\n");
        printf("4: Rechercher un mot partiel\n");
        printf("5: Trier les mots\n");
        printf("6: Statistiques globales\n");
        printf("7: Analyses\n");
        printf("0: Quitter\n");
        printf("======================\n\n");
        printf("Choisissez une option: ");
        scanf("%d", &menu);
        getchar(); 

        switch (menu) {
            case 1:
                analyserTexte();
                break;
            case 2:
                afficherMots();
                break;
            case 3:
                rechercherMotExact();
            break;
            case 4:
                rechercherMotPartiel();
                break;
            case 5:
                trierLesMots();
                break;
            case 6:
                statistique()  ;
                break; 
            case 7 :
                analyses();
            break;     
            case 0:
                running = 0;
                printf("Programme termine.\n");
                break;
            default:
                printf("Option invalide !\n");
        }
    }
    return 0;
}