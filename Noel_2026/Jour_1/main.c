#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NBR_LIGNES  2000

int searchIfExist(int nbr, int nbrli, int tab[2000][2])
{
    size_t i = 0;

    for(i=0 ; i<nbrli ; i++)
    {
        if(tab[i][0] == nbr)
        {
            return i;
        }
    }

    return -1;
}


int comparer_col2(const void *a, const void *b)
{
    // On convertit les pointeurs génériques en pointeurs vers une ligne de 2 int
    const int (*ligne1)[2] = a;
    const int (*ligne2)[2] = b;

    // On compare la 2e colonne (indice 1)
    // Pour un tri du plus grand au plus petit
    if ((*ligne2)[1] > (*ligne1)[1]) return 1;
    if ((*ligne2)[1] < (*ligne1)[1]) return -1;
    return 0;
}


int main(int argc, char *argv[])
{
    int buf[NBR_LIGNES];
    int i = 0;
    int j = 0;
    int ligne = 0;
    int nbrligne = 0;
    int nbrnumero = 0;
    int somme1 = 0;
    int somme2 = 0;
    int tab[NBR_LIGNES][2];


    FILE *fic = NULL;

    fic = fopen("data.txt", "r");

    memset(buf, 0, sizeof(buf));
    for(i=0 ; i<NBR_LIGNES ; i++)
    {
        tab[i][0] = -1;
        tab[i][1] = 0;
    }


    if(fic != NULL)
    {
        printf("fichier ouvert\n");

        do
        {
            fscanf(fic, "%d", &buf[nbrligne]);
            nbrligne++;
        }
        while(!feof(fic));

        fclose(fic);
        fic = NULL;

        printf("Nombre de lignes lues : %d\n", nbrligne);
    }
    else
    {
        printf("Impossible d'ouvrir le fichier data\n");
    }




    //--------------Part 1-----------------
    for(i=0 ; i<nbrligne-1 ; i++)
    {
        //printf("car1= %c, nbr1= %d, dial= ", tab1[i], tab2[i]);

        ligne = searchIfExist(buf[i], nbrligne, tab);
        if(ligne == -1) //On n'est jamais tombé sur ce chiffre
        {                   //On ajoute ce chiffre dans le tableau
            tab[nbrnumero][0] = buf[i];
            tab[nbrnumero][1] = 1;
            nbrnumero++;
        }
        else
        {
            tab[ligne][1]++;
        }



        //printf("%d, Somme1 = %d\n", dial, somme1);
    }

    //On a compter le nombre d'occurences de chaque chiffre dans tab
    //On cherche les 3 plus grandes occurences, pour cela on trie tab sur la 2e colonne
    qsort(tab, NBR_LIGNES, sizeof(tab[0]), comparer_col2);

    //On applique la multiplication des 3 premières plus grandes occurences
    somme1 = tab[0][0] * tab[1][0] * tab[2][0];

    printf("Code1 = %d\n", somme1);


    //--------------Part 2-----------------
    printf("%d %d %d\n", nbrnumero-3, tab[nbrnumero-3][0], tab[nbrnumero-3][1]);
    printf("%d %d %d\n", nbrnumero-2, tab[nbrnumero-2][0], tab[nbrnumero-2][1]);
    printf("%d %d %d\n", nbrnumero-1, tab[nbrnumero-1][0], tab[nbrnumero-1][1]);
    printf("%d %d %d\n", nbrnumero, tab[nbrnumero][0], tab[nbrnumero][1]);

    //On applique la multiplication des 3 premières plus grandes occurences
    somme2 = tab[nbrnumero-3][0] * tab[nbrnumero-2][0] * tab[nbrnumero-1][0];

    printf("Somme2 = %d\n", somme2);

    return 0;
}
