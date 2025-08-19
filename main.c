#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct nod {
    char nume[15];
    int numar_produse;
    struct nod * next;
};

//-------------------COADA--------------------------

struct nod * creare_nod(char num[], int nr){

    struct nod * nou = NULL;
    nou =(struct nod *) malloc (sizeof(struct nod));

    strcpy(nou -> nume, num);
    nou -> numar_produse = nr;
    nou -> next = NULL;

    return nou ;

}

struct nod * adauga(struct nod * head, char num[] , int nr){

    struct nod * ptr = head, *nou = NULL;
    nou = creare_nod(num,nr);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr->next;

    ptr -> next = nou ;
    return head;

}

struct nod * sterge(struct nod * head){

    struct nod * ptr;

    if(head == NULL) return NULL;

    ptr = head;
    head = head -> next;

    free (ptr);

    return head;

}

struct nod * scanare(struct nod * head, int secunde){

    struct nod * ptr = head;

    while(secunde > 0){

        secunde = secunde - ptr -> numar_produse;
        if (secunde > 0) head = sterge(head);

        ptr = ptr-> next;

    }

    return head;


}

struct nod * coada1=NULL, *coada2=NULL;

void bifurcare_coada(struct nod * head){

    struct nod * ptr = head;
    int count=1;

    while(ptr){

        if(count % 2 == 1) coada1 = adauga(coada1, ptr -> nume, ptr -> numar_produse);
        else coada2 = adauga(coada2, ptr -> nume, ptr -> numar_produse);
        
        count ++;
        ptr = ptr -> next;

    }

}

void bifurcare_smart(struct nod * head){

    struct nod * ptr = head;

    while(ptr){

        if(calcul_produse(coada2)<calcul_produse(coada1)) coada2 = adauga(coada2,ptr->nume,ptr->numar_produse);
        else coada1 = adauga(coada1,ptr->nume,ptr->numar_produse);

        ptr = ptr -> next;
    }

}

//-----------------CALCULE--------------

int calcul_produse (struct nod * head){

    int nr = 0;
    struct nod * ptr = head;
    while(ptr){
        nr += ptr -> numar_produse;
        ptr = ptr->next;
    }

    return nr;

}

//----------------AFISARI---------------

void afisare_lista(struct nod * head){

    struct nod * ptr = head;

    while(ptr){

        printf("%s %d\n", ptr -> nume, ptr-> numar_produse);
        ptr = ptr->next;

    }

}

void afisare_nume(struct nod * head){

     struct nod * ptr = head;

    while(ptr){

        printf("%s\n", ptr -> nume);
        ptr = ptr->next;

    }

}


int main (){

    struct nod * coada = NULL;
    int comanda, nr_secunde, nr;
    char cuv[15];

    printf("Astept input: ");
    scanf("%d%d", &comanda, &nr_secunde);

    while(scanf(" %s", cuv) != EOF){

        scanf("%d", &nr);
        coada = adauga (coada,cuv,nr);

    }

    switch (comanda){

        case 1:{

            afisare_lista(coada);

            break;
        }

        case 2:{

            printf("%d", calcul_produse(coada));

            break;

        }

        case 3:{

            bifurcare_coada(coada);
            afisare_nume(coada1);
            afisare_nume(coada2);

            break;

        }

        case 4:{

            bifurcare_smart(coada);
            printf ("COADA1:\n");
            afisare_nume(coada1);
            printf ("COADA2:\n");
            afisare_nume(coada2);

            break;
        }

        case 5:{

            bifurcare_smart(coada);
            printf ("COADA1:\n");
            afisare_nume(coada1);
            printf ("COADA2:\n");
            afisare_nume(coada2);
            printf("\n");


            coada1 = scanare(coada1,nr_secunde);
            coada2 = scanare(coada2,nr_secunde);

            printf ("COADA1:\n");
            afisare_nume(coada1);
            printf ("COADA2:\n");
            afisare_nume(coada2);
           

            break;
        }



    }

}