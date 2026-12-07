#include "DS.h"

/* p-ийн зааж буй Queue-д x утгыг хийнэ */
void q_push(Queue *p, int x)
{
        struct Elm* elm=malloc(sizeof(struct Elm));
        elm->x=x; //utga onoono
        elm->next=NULL; //ard taliig null
        if(p->head==NULL){ //tolgoi null gdg n x n anhnii element
                p->head=p->tail=elm;
        }
        else{ 
                p->tail->next=elm; //odoogiin suuliin elm-n daraagiinh n bidnii oruulj bui shine elm bolno
                p->tail=elm; //suuliig shinechlej elm ee hiine
        }
        p->len++;
}

/* p-ийн зааж буй Queue-с гаргана */
void q_pop(Queue *p)
{
        if(p->head==NULL){ //tolgoigui gedeg n gargah utgagui gsn ug
                return;
        }
        struct Elm* elm=p->head;
        p->head=p->head->next; //ehnii elm ustsan tul daraagiin elm-g head bolgono
        free(elm);
        p->len--;
        
        if (p->head==NULL){
                p->tail=NULL; //queue hooson bolson uyd tail-g mun null bolgono
            }
}

/*
  p-ийн зааж буй Queue-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void q_print(Queue *p)
{
        struct Elm* elm;
        elm=p->head;
        while(elm!=NULL){ //elm null boltol ehnees n hevlene
                printf("%d\n", elm->x);
                elm=elm->next;
        }
        
        
}
