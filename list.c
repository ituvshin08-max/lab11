#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, int x)
{
	/* Энд оруулах үйлдлийг хийнэ үү */
  Elm *e = (Elm*)malloc(sizeof(Elm));
    e->x = x;
    e->next = NULL;
    if(p->len == 0){
        p->head = e;
        p->tail = e;
        p->len++;
    }
    else{
        p->tail->next = e;
        p->tail = e;
        p->len++;
    }

}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, int x)
{
	Elm *e = (Elm*)malloc(sizeof(Elm));
	e->x = x;
    if(p->len == 0){
        e->next = NULL;
        p->head = e;
        p->tail = e;
    }
    else{
        e->next = p->head;
        p->head= e;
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
	if(pos <= 0){
        l_push_front(p, x);
        return;
    }
    if(pos >= p->len){
        l_push_back(p, x);
        return;
    }
	Elm *e = (Elm*)malloc(sizeof(Elm));
    Elm *curr = p->head;
    e->x = x;
    for(int i = 0;i < pos - 1;i++){
        curr = curr->next;
    }
    e->next = curr->next;
    curr->next = e;
    p->len++;
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
  if(p->len == 0){
        return;
    }
    Elm *e = p->head;
	p->head = p->head->next;
    free(e);
    p->len--;
    if(p->len == 0){
        p->tail = NULL;
    }
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
  if(p->len == 0){
        return;
    }
	if(p->len == 1){
        free(p->head);
        p->head = NULL;
        p->tail = NULL;
        p->len--;
        return;
    }
    if(p->len > 1){
        Elm *curr = p->head;
        for(int i = 0;i < p->len - 2;i++){
            curr = curr->next;
        }   
        free(p->tail);
        p->tail = curr;
        p->tail->next = NULL;
        p->len--;
    }
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
if(p->len <= pos || p->len == 0 || pos < 0){
        return;
    }
    if(pos <= 0){
        l_pop_front(p);
        return;
    }
    if(pos >= p->len- 1){
        l_pop_back(p);
        return;
    }
    Elm *curr = p->head;
    for(int i = 0;i < pos - 1;i++){
        curr = curr->next;
    }
    Elm *e = curr->next;
    curr->next = e-> next;
    free(e);
    p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
  Elm *curr = p->head;
    while(curr != NULL){
        printf("%d\n", curr->x);
        curr = curr->next;
    }
}

/*
  p-ийн зааж буй List-с x тоог хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, int x)
{
	Elm *curr = p->head;
    while(curr != NULL){
        if(curr->x == x){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
