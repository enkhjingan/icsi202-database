#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
  Elm *elm=malloc(sizeof(struct Elm));
  if (!elm){
    fprintf(stderr, "Memory allocation failed in l_push_back.\n");
    exit(EXIT_FAILURE);
  }
  elm->x=x;
  elm->next=NULL; 

  if(p->head==NULL){ //list hooson bol
    p->head=elm; 
  }
  else{
    p->tail->next=elm; //suuliin nexted 
  } 

  p->tail=elm; //suuld elmiig onoono
  p->tail->next=NULL; //nextiig null bolgono
  p->len++;
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, Student x)
{
	Elm *elm=malloc(sizeof(struct Elm));
  if (!elm){
    fprintf(stderr, "Memory allocation failed in l_push_front.\n");
    exit(EXIT_FAILURE);
  }
  elm->x=x;
  elm->next=p->head;

  p->head=elm;

  if (p->tail == NULL) { // List was empty
      p->tail = elm;
  }
  p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, Student x, int pos){
	if (pos <= 0) {
    l_push_front(p, x);
  } 
  else if (pos >= p->len) {
    l_push_back(p, x);
  } 
  else{
    Elm *elm = malloc(sizeof(Elm));
    if (!elm) {
        fprintf(stderr, "Memory allocation failed in l_insert.\n");
        exit(EXIT_FAILURE);
    }
    elm->x = x;

    Elm *prev = p->head;
    for (int i = 0; i < pos - 1; i++) {
        prev = prev->next;
    }

    elm->next = prev->next;
    prev->next = elm;

    p->len++;
  }
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
	if (p->head == NULL) {
    return;
  }

  Elm *temp = p->head;
  p->head = p->head->next;
  free(temp);

  p->len--;

  if (p->head == NULL) { // List became empty
      p->tail = NULL;
  }
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
  if (p->head == NULL) {
    return;
  }

  if (p->head == p->tail) { // One element
      free(p->head);
      p->head = p->tail = NULL;
  } else {
      Elm *prev = p->head;
      while (prev->next != p->tail) {
          prev = prev->next;
      }
      free(p->tail);
      p->tail = prev;
      p->tail->next = NULL;
  }

  p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
  if (p->head == NULL || pos < 0 || pos >= p->len) {
    return;
  }

  if (pos == 0) {
    l_pop_front(p);
  } 
  else if (pos == p->len - 1) {
    l_pop_back(p);
  } 
  else {
    Elm *prev = p->head;
    for (int i = 0; i < pos - 1; i++) {
        prev = prev->next;
    }
    Elm *to_delete = prev->next;
    prev->next = to_delete->next;
    free(to_delete);

    p->len--;
  }
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
  Elm *current=p->head;
  while(current!=NULL){
    printf("%s %s %s\n", current->x.ovog, current->x.ner, current->x.id);
    current=current->next;
  }
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
  if (p->head == NULL) {
    return NULL;
  } 
  else{
    Elm *current=p->head;
    while (current){
        if(strcmp(current->x.id,id)==0){
          return current;
        }
        current=current->next;
    }
    return NULL;
  }
}
