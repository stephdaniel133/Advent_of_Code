#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAB_DIM  141


int main(int argc, char *argv[])
{
    char buf[TAB_DIM+1];
    int i = 0;
    int j = 0;
    int x = 0;
    int y = 0;
    int w = 0;
    int z = 0;
    int somme1 = 0;
    int somme2 = 0;
    char tab[TAB_DIM][TAB_DIM];


    FILE *fic = NULL;

    fic = fopen("data.txt", "r");

    memset(buf, 0, sizeof(buf));
    memset(tab, 0, sizeof(tab));


    //Lecture du puzzle
    if(fic != NULL)
    {
        printf("fichier ouvert\n");

        for(i=0 ; i<TAB_DIM ; i++)
        {
            fgets(buf, TAB_DIM+1, fic);
            memcpy(tab[i], buf, TAB_DIM);
            fgetc(fic); //On echappe le saut à la ligne
        }

        fclose(fic);
        fic = NULL;
    }
    else
    {
        printf("Impossible d'ouvrir le fichier data\n");
    }

    for(i=0 ; i<TAB_DIM ; i++)
    {
        for(j=0 ; j<TAB_DIM ; j++)
        {
            printf("%c ", tab[i][j]);
        }
        printf("\n");
    }
    printf("\n");


    //--------------Part 1-----------------
    for(y=0 ; y<TAB_DIM ; y++)
    {
        for(x=0 ; x<TAB_DIM ; x++)
        {
            if(tab[x][y] == '#')
            {
                for(z=x+1 ; z<TAB_DIM ; z++)
                {
                    if(tab[z][y] == '#')
                    {
                        if((y+z-x) < TAB_DIM)
                        {
                            if((tab[x][y+z-x] == '#') && (tab[z][y+z-x] == '#'))
                                somme1 += 1;
                        }
                    }
                }
            }
        }
    }

    printf("Somme1 = %d\n", somme1);

    //--------------Part 2-----------------
    for(x=0 ; x<TAB_DIM ; x++)
    {
        for(y=0 ; y<TAB_DIM ; y++)
        {
            if(tab[x][y] == '#')
            {
                for(z=x+1 ; z<TAB_DIM ; z++)
                {
                    for(w=y+1 ; w<TAB_DIM ; w++)
                    {
                        if(tab[z][w] == '#')
                        {
                            if(((y-(z-x)) >= 0) && ((z+(w-y)) < TAB_DIM))
                            {
                                if((tab[x+w-y][y-(z-x)] == '#') && (tab[z+w-y][w-(z-x)] == '#'))
                                    somme2 += 1;
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Somme2 = %d\n", somme1 + somme2);

    return 0;
}
