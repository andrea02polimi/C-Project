#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<limits.h>

#define MAX_DIM_RIGA 6000

typedef struct N{
    int autonomia;
    struct N* auto_successiva;
}nodo_auto;

typedef struct Nodo{
    int distanza;
    int max_autonomia;
    int numero_auto_nel_parco;
    struct Nodo* stazione_padre;
    struct Nodo* stazione_sx;
    struct Nodo* stazione_dx;
    nodo_auto* parco_auto;
}nodo_stazione;

typedef struct Tappa{
    int distanza;
    struct Tappa* tappa_successiva;
}nodo_tappa;

typedef nodo_auto* Ptr_auto;
typedef nodo_stazione* Ptr_stazione;
typedef nodo_tappa* Ptr_tappa;

Ptr_stazione crea_stazione(int distanza);
void inserisci_in_testa_a_parco_auto(Ptr_auto *testa_parco_auto, int autonomia);
Ptr_stazione cerca_stazione(Ptr_stazione radice, int distanza);
Ptr_stazione minimo(Ptr_stazione stazione);
Ptr_stazione massimo(Ptr_stazione stazione);
Ptr_stazione predecessore(Ptr_stazione stazione);
Ptr_stazione successore(Ptr_stazione stazione);
void aggiungi_stazione(Ptr_stazione *radice, Ptr_stazione stazione);
void demolisci_stazione(Ptr_stazione *radice, Ptr_stazione stazione);
Ptr_auto rottama_auto(Ptr_auto testa_parco_auto, int autonomia);
int esiste_auto_con_quella_autonomia(Ptr_auto testa_parco_auto,int autonomia);
Ptr_auto distruggi_parco_auto(Ptr_auto testa_parco_auto);
Ptr_tappa distruggi_lista_tappe(Ptr_tappa testa_percorso);
int massimo_lista(Ptr_auto testa_parco_auto);
Ptr_tappa inserisci_in_testa_a_percorso(Ptr_tappa testa_percorso, int distanza);
Ptr_stazione pianifica_percorso1(Ptr_stazione stazione_partenza,Ptr_stazione stazione_arrivo, int *flag);
void stampa_percorso(Ptr_tappa testa_percorso);
Ptr_tappa pianifica_percorso2(Ptr_stazione stazione_partenza,Ptr_stazione stazione_arrivo,int* flag,Ptr_stazione radice);
void stampa_dalla_coda(Ptr_tappa testa_percorso);
void stampa_percorso_contrario(Ptr_tappa testa_percorso);



int main(){
    char riga_comando[MAX_DIM_RIGA];
    char* comando;
    char* valore_numerico;
    int distanza;
    int numero_auto;
    int indice;
    int autonomia_auto;
    Ptr_stazione radice,stazione;
    int trovata_auto;
    int partenza, arrivo;
    Ptr_tappa testa_percorso;
    Ptr_stazione stazione_arrivo;
    Ptr_stazione stazione_partenza;
    Ptr_stazione tappa;
    int flag;

    radice=NULL;
    testa_percorso=NULL;

    while(fgets(riga_comando,MAX_DIM_RIGA,stdin)!=NULL){

        comando=strtok(riga_comando," ");

        if(strcmp(comando, "aggiungi-stazione")==0){

            valore_numerico=strtok(NULL," ");
            distanza=atoi(valore_numerico);

            stazione=cerca_stazione(radice,distanza);

            if(stazione==NULL){
                stazione=crea_stazione(distanza);
                aggiungi_stazione(&radice,stazione);

                valore_numerico=strtok(NULL," ");
                numero_auto=atoi(valore_numerico);

                stazione->numero_auto_nel_parco=numero_auto;

                for(indice=numero_auto;indice>0;indice--){
                    valore_numerico=strtok(NULL," ");
                    autonomia_auto=atoi(valore_numerico);

                    inserisci_in_testa_a_parco_auto(&(stazione->parco_auto),autonomia_auto);

                    if(autonomia_auto>stazione->max_autonomia){
                        stazione->max_autonomia=autonomia_auto;
                    }
                }
                printf("aggiunta\n");
            }else{
                printf("non aggiunta\n");
            }
        }

        if(strcmp(comando,"demolisci-stazione")==0){

            valore_numerico=strtok(NULL," ");
            distanza=atoi(valore_numerico);

            stazione=cerca_stazione(radice,distanza);

            if(stazione!=NULL){
                stazione->parco_auto=distruggi_parco_auto(stazione->parco_auto);
                demolisci_stazione(&(radice),stazione);

                printf("demolita\n");
            }else{
                printf("non demolita\n");
            }
        }

        if(strcmp(comando,"aggiungi-auto")==0){

            valore_numerico=strtok(NULL," ");
            distanza=atoi(valore_numerico);

            stazione=cerca_stazione(radice,distanza);

            if(stazione!=NULL&&stazione->numero_auto_nel_parco<=512){
                valore_numerico=strtok(NULL," ");
                autonomia_auto=atoi(valore_numerico);

                inserisci_in_testa_a_parco_auto(&(stazione->parco_auto),autonomia_auto);
                (stazione->numero_auto_nel_parco)++;
                if(autonomia_auto>stazione->max_autonomia){
                    stazione->max_autonomia=autonomia_auto;
                }
                printf("aggiunta\n");
            }else{
                printf("non aggiunta\n");
            }
        }

        if(strcmp(comando,"rottama-auto")==0){

            valore_numerico=strtok(NULL," ");
            distanza=atoi(valore_numerico);

            stazione=cerca_stazione(radice,distanza);

            if(stazione!=NULL){

                valore_numerico=strtok(NULL," ");
                autonomia_auto=atoi(valore_numerico);

                trovata_auto=esiste_auto_con_quella_autonomia(stazione->parco_auto,autonomia_auto);

                if(trovata_auto==1){
                    stazione->parco_auto=rottama_auto(stazione->parco_auto,autonomia_auto);
                    printf("rottamata\n");
                    (stazione->numero_auto_nel_parco)--;
                    if(autonomia_auto==stazione->max_autonomia){
                        stazione->max_autonomia=massimo_lista(stazione->parco_auto);
                    }
                }else{
                    printf("non rottamata\n");
                }
            }else{
                printf("non rottamata\n");
            }
        }
        if(strcmp(comando,"pianifica-percorso")==0){
            if(testa_percorso!=NULL){
                testa_percorso=distruggi_lista_tappe(testa_percorso);
            }

            flag=1;

            valore_numerico=strtok(NULL," ");
            partenza=atoi(valore_numerico);

            valore_numerico=strtok(NULL," ");
            arrivo=atoi(valore_numerico);

            if(partenza==arrivo){
                printf("%d\n",arrivo);
            }

            if(partenza<arrivo){
                testa_percorso=inserisci_in_testa_a_percorso(testa_percorso,arrivo);

                stazione_partenza=cerca_stazione(radice,partenza);
                stazione_arrivo=cerca_stazione(radice,arrivo);



                tappa=pianifica_percorso1(stazione_partenza,stazione_arrivo,&(flag));

                testa_percorso=inserisci_in_testa_a_percorso(testa_percorso,tappa->distanza);

                while(flag==1&&tappa->distanza!=partenza){
                    tappa=pianifica_percorso1(stazione_partenza,tappa,&(flag));

                    testa_percorso=inserisci_in_testa_a_percorso(testa_percorso,tappa->distanza);
                }
                if(flag==0){
                    printf("nessun percorso\n");
                }else{
                    stampa_percorso(testa_percorso);
                }
            }else{
                if(partenza>arrivo){

                    stazione_partenza=cerca_stazione(radice,partenza);
                    stazione_arrivo=cerca_stazione(radice,arrivo);

                    testa_percorso=pianifica_percorso2(stazione_partenza,stazione_arrivo,&(flag),radice);

                    if(flag==0){

                        printf("nessun percorso\n");
                    }else{
                        stampa_percorso(testa_percorso);
                    }

                }


            }

        }

    }

    return 0;
}

Ptr_stazione crea_stazione(int distanza){
    Ptr_stazione nuova_stazione;

    nuova_stazione=malloc(sizeof(nodo_stazione));

    nuova_stazione->distanza=distanza;
    nuova_stazione->max_autonomia=0;
    nuova_stazione->stazione_padre=NULL;
    nuova_stazione->stazione_sx=NULL;
    nuova_stazione->stazione_dx=NULL;
    nuova_stazione->parco_auto=NULL;
    nuova_stazione->numero_auto_nel_parco=0;

    return nuova_stazione;
}


void inserisci_in_testa_a_parco_auto(Ptr_auto *testa_parco_auto, int autonomia){
    Ptr_auto tmp;
    tmp=malloc(sizeof(nodo_auto));
    if(tmp!=NULL){
        tmp->autonomia=autonomia;
        tmp->auto_successiva=*testa_parco_auto;
        *testa_parco_auto=tmp;
    }else{
        printf("Mem. esaurita\n");
    }
}


Ptr_stazione cerca_stazione(Ptr_stazione radice, int distanza){
    if(radice==NULL){
        return radice;
    }
    if(radice->distanza==distanza){
        return radice;
    }
    if(distanza<radice->distanza){
        return cerca_stazione(radice->stazione_sx,distanza);
    }else{
        return cerca_stazione(radice->stazione_dx,distanza);
    }
}


Ptr_stazione minimo(Ptr_stazione stazione){
    while(stazione->stazione_sx!=NULL){
        stazione=stazione->stazione_sx;
    }
    return stazione;
}


Ptr_stazione massimo(Ptr_stazione stazione){
    while(stazione->stazione_dx!=NULL){
        stazione=stazione->stazione_dx;
    }
    return stazione;
}


Ptr_stazione predecessore(Ptr_stazione stazione){
    Ptr_stazione y;
    y=NULL;

    if(stazione==NULL){
        return stazione;
    }
    if(stazione->stazione_sx!=NULL){
        return massimo(stazione->stazione_sx);
    }

    y=stazione->stazione_padre;

    while(y!=NULL&&stazione==y->stazione_sx){
        stazione=y;
        y=y->stazione_padre;
    }
    return y;
}


Ptr_stazione successore(Ptr_stazione stazione){
    Ptr_stazione y;
    y=NULL;

    if(stazione==NULL){
        return stazione;
    }
    if(stazione->stazione_dx!=NULL){
        return minimo(stazione->stazione_dx);
    }

    y=stazione->stazione_padre;

    while(y!=NULL&&stazione==y->stazione_dx){
        stazione=y;
        y=y->stazione_padre;
    }
    return y;
}


void aggiungi_stazione(Ptr_stazione *radice, Ptr_stazione stazione){
    Ptr_stazione x;
    Ptr_stazione y;

    y=NULL;
    x=*radice;

    while(x!=NULL){
        y=x;
        if(stazione->distanza<x->distanza){
            x=x->stazione_sx;
        }else{
            x=x->stazione_dx;
        }
    }
    stazione->stazione_padre=y;
    if(y==NULL){
        *radice=stazione;
    }else{
        if(stazione->distanza<y->distanza){
            y->stazione_sx=stazione;
        }else{
            y->stazione_dx=stazione;
        }
    }
}


void demolisci_stazione(Ptr_stazione *radice, Ptr_stazione stazione){
    Ptr_stazione x;
    Ptr_stazione y;

    x=NULL;
    y=NULL;

    if(stazione->stazione_sx==NULL||stazione->stazione_dx==NULL){
        y=stazione;
    }else{
        y=successore(stazione);
    }
    if(y->stazione_sx!=NULL){
        x=y->stazione_sx;
    }else{
        x=y->stazione_dx;
    }
    if(x!=NULL){
        x->stazione_padre=y->stazione_padre;
    }
    if(y->stazione_padre==NULL){
        *radice=x;
    }else{
        if(y==y->stazione_padre->stazione_sx){
            y->stazione_padre->stazione_sx=x;
        }else{
            y->stazione_padre->stazione_dx=x;
        }
    }
    if(y!=stazione){//caso 3
        stazione->distanza=y->distanza;
        stazione->max_autonomia=y->max_autonomia;
        stazione->parco_auto=y->parco_auto;
        stazione->numero_auto_nel_parco=y->numero_auto_nel_parco;
    }
    free(y);
}


Ptr_auto rottama_auto(Ptr_auto testa_parco_auto, int autonomia){
    Ptr_auto curr,prec,tmp;
    int found;

    found=0;
    curr=testa_parco_auto;
    prec=NULL;
    while(curr&&!found){
        if(curr->autonomia==autonomia){
            found=1;
            tmp=curr;
            curr=curr->auto_successiva;
            if(prec!=NULL){
                prec->auto_successiva=curr;
            }else{
                testa_parco_auto=curr;
            }
            free(tmp);
        }
        else{
            prec=curr;
            curr=curr->auto_successiva;
        }
    }
    return testa_parco_auto;
}


int esiste_auto_con_quella_autonomia(Ptr_auto testa_parco_auto,int autonomia){
    if(testa_parco_auto==NULL){
        return 0;
    }
    if(testa_parco_auto->autonomia==autonomia){
        return 1;
    }
    return esiste_auto_con_quella_autonomia(testa_parco_auto->auto_successiva,autonomia);
}


Ptr_auto distruggi_parco_auto(Ptr_auto testa_parco_auto){
    Ptr_auto tmp;
    while(testa_parco_auto!=NULL){
        tmp=testa_parco_auto;
        testa_parco_auto=testa_parco_auto->auto_successiva;
        free(tmp);
    }
    return NULL;
}


Ptr_tappa distruggi_lista_tappe(Ptr_tappa testa_percorso){
    Ptr_tappa tmp;
    while(testa_percorso!=NULL){
        tmp=testa_percorso;
        testa_percorso=testa_percorso->tappa_successiva;
        free(tmp);
    }
    return NULL;
}


int massimo_lista(Ptr_auto testa_parco_auto){
    int sol;
    Ptr_auto curr;
    if(testa_parco_auto==NULL){
        return 0;
    }
    sol=testa_parco_auto->autonomia;

    curr=testa_parco_auto->auto_successiva;
    while(curr!=NULL){
        if(curr->autonomia>sol){
            sol=curr->autonomia;
        }
        curr=curr->auto_successiva;
    }
    return sol;
}


Ptr_tappa inserisci_in_testa_a_percorso(Ptr_tappa testa_percorso, int distanza){
    Ptr_tappa tmp;
    tmp=malloc(sizeof(nodo_tappa));
    if(tmp!=NULL){
        tmp->distanza=distanza;
        tmp->tappa_successiva=testa_percorso;
        testa_percorso=tmp;
    }else{
        printf("Mem. esaurita\n");
    }
    return testa_percorso;
}


Ptr_stazione pianifica_percorso1(Ptr_stazione stazione_partenza,Ptr_stazione stazione_arrivo, int *flag){
    Ptr_stazione stazione_curr;

    stazione_curr=stazione_partenza;
    while(stazione_curr->distanza!=stazione_arrivo->distanza){
        if(stazione_curr->distanza+stazione_curr->max_autonomia>=stazione_arrivo->distanza){
            return stazione_curr;
        }
        stazione_curr=successore(stazione_curr);
    }
    *flag=0;
    return stazione_curr;
}


void stampa_percorso(Ptr_tappa testa_percorso){
    while(testa_percorso!=NULL){
        printf("%d ",testa_percorso->distanza);
        testa_percorso=testa_percorso->tappa_successiva;
        if(testa_percorso->tappa_successiva==NULL){
            printf("%d",testa_percorso->distanza);
            testa_percorso=testa_percorso->tappa_successiva;
        }
    }
    printf("\n");
}


void stampa_dalla_coda(Ptr_tappa testa_percorso){
    stampa_percorso_contrario(testa_percorso);
    printf("\n");
}

void stampa_percorso_contrario(Ptr_tappa testa_percorso){
    if(testa_percorso==NULL){
        return;
    }
    if(testa_percorso->tappa_successiva!=NULL){
        stampa_percorso_contrario(testa_percorso->tappa_successiva);
        printf(" ");
    }
    printf("%d",testa_percorso->distanza);
}


Ptr_tappa pianifica_percorso2(Ptr_stazione stazione_partenza,Ptr_stazione stazione_arrivo,int* flag,Ptr_stazione radice){

    Ptr_tappa testa_percorso_tmp,testa_percorso_sol,testa_tmp;
    int range;
    int trovato;
    int aggiornato;
    int da_raggiungere;
    Ptr_stazione stazione_curr,stazione;
    Ptr_stazione stazione_che_va_piu_lontana;
    Ptr_stazione stazione_supp;

    testa_percorso_tmp=NULL;
    testa_percorso_sol=NULL;
    testa_tmp=NULL;

    if(stazione_partenza->distanza-stazione_partenza->max_autonomia<=stazione_arrivo->distanza){
        testa_percorso_sol=inserisci_in_testa_a_percorso(testa_percorso_sol,stazione_partenza->distanza);
        testa_percorso_sol=inserisci_in_testa_a_percorso(testa_percorso_sol,stazione_arrivo->distanza);
        return testa_percorso_sol;
    }

    testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,stazione_partenza->distanza);
    testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,-1);//-1 separatore

    range=stazione_partenza->distanza-stazione_partenza->max_autonomia;
    stazione_curr=predecessore(stazione_partenza);


    if(stazione_curr->distanza==stazione_arrivo->distanza){

        *flag=0;
        distruggi_lista_tappe(testa_percorso_tmp);
        return NULL;
    }

    stazione_che_va_piu_lontana=stazione_partenza;
    while(stazione_curr!=NULL&&stazione_curr->distanza>=range){
        testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,stazione_curr->distanza);
        if(stazione_curr->distanza-stazione_curr->max_autonomia<=stazione_che_va_piu_lontana->distanza-stazione_che_va_piu_lontana->max_autonomia){
            stazione_che_va_piu_lontana=stazione_curr;
        }
        stazione_curr=predecessore(stazione_curr);
    }

    if(stazione_che_va_piu_lontana==stazione_partenza){

        *flag=0;
        distruggi_lista_tappe(testa_percorso_tmp);
        return NULL;
    }

    testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,-1);
    aggiornato=0;


    while(stazione_curr!=NULL&&stazione_curr->distanza!=stazione_arrivo->distanza){

        range=stazione_che_va_piu_lontana->distanza-stazione_che_va_piu_lontana->max_autonomia;

        while(stazione_curr->distanza!=stazione_arrivo->distanza&&stazione_curr->distanza>=range){

            testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,stazione_curr->distanza);
            if(stazione_curr->distanza-stazione_curr->max_autonomia<=stazione_che_va_piu_lontana->distanza-stazione_che_va_piu_lontana->max_autonomia){
                stazione_che_va_piu_lontana=stazione_curr;
                aggiornato=1;
            }

            stazione_curr=predecessore(stazione_curr);
        }
        if(aggiornato==0&&stazione_curr->distanza!=stazione_arrivo->distanza){
            //printf("sono qui\n");
            *flag=0;
            distruggi_lista_tappe(testa_percorso_tmp);
            return NULL;
        }

        if(stazione_curr->distanza==stazione_arrivo->distanza){
            testa_tmp=testa_percorso_tmp;
            while(testa_tmp->distanza!=-1){
                testa_tmp=testa_tmp->tappa_successiva;
            }
            testa_tmp=testa_tmp->tappa_successiva;
            stazione_supp=cerca_stazione(radice,testa_tmp->distanza);
            if(!(stazione_supp->distanza-stazione_supp->max_autonomia<=stazione_arrivo->distanza)){
                testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,-1);
            }

        }

        aggiornato=0;
        if(stazione_curr->distanza!=stazione_arrivo->distanza){
            testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,-1);
        }

        stazione_curr=successore(stazione_curr);
        if(stazione_curr->distanza!=stazione_arrivo->distanza){
            stazione_curr=predecessore(stazione_curr);
        }
    }
    testa_percorso_tmp=inserisci_in_testa_a_percorso(testa_percorso_tmp,stazione_curr->distanza);
    testa_tmp=testa_percorso_tmp;
    da_raggiungere=testa_percorso_tmp->distanza;

    while(testa_percorso_tmp->distanza!=-1){
        testa_percorso_tmp=testa_percorso_tmp->tappa_successiva;
    }
    testa_percorso_tmp=testa_percorso_tmp->tappa_successiva;

    trovato=0;

    testa_percorso_sol=inserisci_in_testa_a_percorso(testa_percorso_sol,stazione_arrivo->distanza);


    while(testa_percorso_tmp->distanza!=stazione_partenza->distanza){
        while(trovato==0&&testa_percorso_tmp->distanza!=-1){
            stazione=cerca_stazione(radice,testa_percorso_tmp->distanza);
            if(stazione->distanza-stazione->max_autonomia<=da_raggiungere){
                testa_percorso_sol=inserisci_in_testa_a_percorso(testa_percorso_sol,testa_percorso_tmp->distanza);
                trovato=1;
                da_raggiungere=testa_percorso_sol->distanza;
            }
            testa_percorso_tmp=testa_percorso_tmp->tappa_successiva;
        }
        if(trovato==0&&testa_percorso_tmp->distanza!=stazione_partenza->distanza){
            *flag=0;
            distruggi_lista_tappe(testa_percorso_sol);
            distruggi_lista_tappe(testa_percorso_tmp);
            return NULL;
        }
        trovato=0;
        while(testa_percorso_tmp->distanza!=-1&&testa_percorso_tmp->distanza!=stazione_partenza->distanza){
            testa_percorso_tmp=testa_percorso_tmp->tappa_successiva;
        }
        testa_percorso_tmp=testa_percorso_tmp->tappa_successiva;
    }
    testa_percorso_sol=inserisci_in_testa_a_percorso(testa_percorso_sol,stazione_partenza->distanza);
    testa_tmp=distruggi_lista_tappe(testa_tmp);
    return testa_percorso_sol;
}
