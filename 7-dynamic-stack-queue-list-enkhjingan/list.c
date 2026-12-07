#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, int x)
{
  struct Elm* elm=malloc(sizeof(struct Elm));
  elm->x=x; //utga onoono
  elm->next=NULL; //daraagiin element baihgui tul null bolgono

  if(p->head==NULL){ //jagsaalt hooson bol
    p->head=p->tail=elm; 
  }
  else{
    p->tail->next=elm; //suuliin elm araas shine utga orj irne
    p->tail=elm;
  }

  p->len++;
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, int x)
{
	struct Elm* elm=malloc(sizeof(struct Elm));
  elm->x=x;

  if(p->head==NULL){ //jagsaalt hooson bol
    p->head=p->tail=elm;
  } 
  else{
    elm->next=p->head;
    p->head=elm;
  }

  p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, int x, int pos)
{
	struct Elm *elm=malloc(sizeof(struct Elm));
  elm->x=x;

  if(pos>=p->len){ //oruulah bairlal urtaas ih bol hamgiin suuld pushlne
    l_push_back(p, x); 
    return;
  }
  if(pos==0){ //hamgiin ehend hiih bol push_front funktsiig duudna
    l_push_front(p, x);
    return;
  }

  struct Elm *prev=p->head; //umnuh elmm hadgalah huvisagch
  int i=0;
  while(i<pos-1){
    prev=prev->next;
    i++;
  }

  elm->next=prev->next;
  prev->next=elm;
  p->len++;
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
	if(!p->head){ //list hooson bol yu ch hiihgui
    return;
  }
  
  struct Elm *elm=p->head; //ustgah element
  elm=elm->next;
  free(p->head);
  p->head=elm;
  p->len--;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
	if(!p->head) //list hooson bol yu ch hiihgui
    return;
  if(p->len==1){ //herev gants l elementtai list bol pop_front funkts duudna
    l_pop_front(p);
    return;
  }
  else
  {
    Elm *prev=p->head;
    while(prev->next!=p->tail){
      prev=prev->next; //suuliin elementiin umnuh elm oloh
    }
    free(p->tail);
    p->tail=prev;
    p->tail->next=NULL;
  }
  p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
	if(pos==0){ //hamgiin ehniih bvl 
    l_pop_front(p); 
    return;
  }

  if(pos==p->len-1){ //suul elm baival
    l_pop_back(p); 
    return;
  }

  if(pos>=p->len){ //ustgah bairlal lenees urt bol yu ch hiihgui
    return;
  }

  struct Elm *prev=p->head;
  int i=0;
  while(i<pos-1){
    prev=prev->next;
    i++;
  }

  struct Elm* elm=prev->next;
  prev->next=elm->next;
  free(elm);
  p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
  if(p->head==NULL){ //hooson listees yu ch hevlehgui
    return;
  }

  struct Elm *elm;
  elm=p->head; //tolgoig hadgaljj avna
  while(elm!=NULL){ //zaaj bui elm hooson bish bol hevleh zamaar yvna
    printf("%d\n", elm->x);
    elm=elm->next;
  }
}

/*
  p-ийн зааж буй List-с x тоог хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, int x)
{
	if(p->head==NULL){ //hooson bol baihgui, tiimes null butsaana
    return NULL;
  }

	struct Elm* current=p->head; //tolgoig hadgalna
  while(current!=NULL){ //tolgoinoos duusah hurtel haritsuulna
    if(current->x==x){ //baval butsaana
      return current;
    }
    current=current->next;
  }
  return NULL;
}
