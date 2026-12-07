#include "DS.h"
/*
  p-ийн зааж буй Stack-т x утгыг оруулна
 */
void s_push(Stack *p, int x)
{
        struct Elm *elm;
        elm=(struct Elm *)malloc(sizeof(struct Elm));
        elm->x=x;
        elm->next=p->top; //shineer nemegdeh elm-d x utgiig onooh
        p->top=elm; //shine elm n umnuh top-g zaana
        p->len++;
}
/*
  p-ийн зааж буй Stack-аас гарах функц
 */
void s_pop(Stack *p) //hamgiin suuld nemsen utgiig gargah funkts
{
        if(p->top!=NULL){ //hooson bish stack
                Elm* elm=p->top;
                p->top=p->top->next; //topd suuleese 2t orson elm-g onoono
                free(elm); //zai chuluulnu
                p->len--;
        }
}
/*
    p-ийн зааж буй Stack-д байгаа элементүүдийг хэвлэх функц.
    Хамгийн сүүлд орсон элементээс эхлэн дарааллаар, нэг мөрөнд
    нэг л элемент хэвлэнэ.
 */
void s_print(Stack *p)
{
        struct Elm* elm;
        elm=p->top;
        while(elm!=NULL) {
                printf("%d\n", elm->x);
                elm=elm->next;
        }
}
