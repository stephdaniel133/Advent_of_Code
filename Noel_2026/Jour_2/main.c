#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NBR_CARAC  1000

int countLetter(char tab[], char letter)
{
    size_t i = 0;
    int cpt = 0;

    for(i=0 ; i<strlen(tab) ; i++)
    {
        if(tab[i] == letter)
            cpt++;
    }

    return cpt;
}


int main(int argc, char *argv[])
{
    char buf[] = "roygbv";
    int i = 0;  //indice de tab
    int j = 0;  //indice de buf
    int jold = 0;  //indice du caractère précédent dans buf
    int somme1 = 0;
    int somme2 = 0;
    char tab[NBR_CARAC];
    int tab1[6];


    FILE *fic = NULL;

    fic = fopen("data.txt", "r");

    memset(tab, 0, sizeof(tab));
    memset(tab1, 0, sizeof(tab1));


    if(fic != NULL)
    {
        printf("fichier ouvert\n");

        fgets(tab, NBR_CARAC, fic);

        fclose(fic);
        fic = NULL;
    }
    else
    {
        printf("Impossible d'ouvrir le fichier data\n");
    }


    //--------------Part 1-----------------
    for(i=0 ; i<strlen(tab) ; i++)
    {
        printf("tab= %c, ", tab[i]);
        //for(j=jold+1 ; j<strlen(buf) ; j++)
        do
        {
            j++;
            if(j > strlen(buf))
                j = 0;

            if(tab[i] == buf[j])
            {
                if((j - jold) > 0)
                {
                    somme1 += j - jold;
                    printf("augmentation de %d\n", j - jold);
                }
                else
                {
                    somme1 += strlen(buf) - jold + j;
                    printf("augmentation de %d\n", (int)strlen(buf) - jold + j);
                }

                jold = j;
                break;
            }
        }
        while(1);
    }

    printf("Somme1 = %d\n", somme1);

    //--------------Part 2-----------------
    //Il faut compter le nombre de R, puis de V, B, G, Y et enfin O
    //entre chaque lettre identique, on ajoute 6, quand on passe à la lettre suivante,
    // on ajoute 5 ou 4 s'il n'y en a pas et ainsi de suite

    //On compte le nombre de R
    tab1[0] = countLetter(tab, 'r');
    tab1[1] = countLetter(tab, 'v');
    tab1[2] = countLetter(tab, 'b');
    tab1[3] = countLetter(tab, 'g');
    tab1[4] = countLetter(tab, 'y');
    tab1[5] = countLetter(tab, 'o');

    somme2 += tab1[0] * 6;
    if(tab1[1] != 0)
        somme2 += 5 + (tab1[1] - 1) * 6;
    else
        somme2 -= 1;
    if(tab1[2] != 0)
        somme2 += 5 + (tab1[2] - 1) * 6;
    else
        somme2 -= 1;
    if(tab1[3] != 0)
        somme2 += 5 + (tab1[3] - 1) * 6;
    else
        somme2 -= 1;
    if(tab1[4] != 0)
        somme2 += 5 + (tab1[4] - 1) * 6;
    else
        somme2 -= 1;
    if(tab1[5] != 0)
        somme2 += 5 + (tab1[5] - 1) * 6;

    printf("Somme2 = %d\n", somme2);

    return 0;
}
