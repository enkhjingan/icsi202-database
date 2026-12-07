#include "DS.h"
#define RED 1
#define BLACK 0

//node red uu gedgiig shalgaj butsaana
static int is_red(Elm *h){
        return h != NULL && h->color == RED; 
}

//baruun ulaan salaa baigaa bol zuun erguulj modiig tentsverjuulne
static Elm *rotate_left(Elm *h) {
        Elm *x = h->R;
        h->R = x->L;
        x->L = h;
        x->color = h->color;
        h->color = RED;
        return x;
}
    
//zuun ulaan salaa baigaa bol baruun erguulj modiig tentsverjuulne
static Elm *rotate_right(Elm *h) {
        Elm *x = h->L;
        h->L = x->R;
        x->R = h;
        x->color = h->color;
        h->color = RED;
        return x;
}
    
//oroi bolon hoyr hajuugiin ungiig solij balancetai bolgono
static void flip_colors(Elm *h) {
        h->color ^= 1;
        if (h->L) h->L->color ^= 1;
        if (h->R) h->R->color ^= 1;
}
    
//zuun taliin salaagaar ulaan salaa shiljuulehed hereglene, ustgaliin uyd ashiglana
static Elm *move_red_left(Elm *h) {
        flip_colors(h);
        if (is_red(h->R->L)) {
                h->R = rotate_right(h->R);
                h = rotate_left(h);
                flip_colors(h);
        }
        return h;
}

//baruun taliin salaagaar ulaan salaa shiljuulehed hereglene
static Elm *move_red_right(Elm *h) {
        flip_colors(h);
        if (is_red(h->L->L)) {
                h = rotate_right(h);
                flip_colors(h);
        }
        return h;
}
    
//deed oroig tentsverjuulehed hereglene
static Elm *fix_up(Elm *h) {
        if (is_red(h->R)) h = rotate_left(h);
        if (is_red(h->L) && is_red(h->L->L)) h = rotate_right(h);
        if (is_red(h->L) && is_red(h->R)) flip_colors(h);
        return h;
}
    
//hamgiin baga (zuun zahiin) node-iig olno
static Elm *min_node(Elm *h) {
        while (h->L) h = h->L;
        return h;
}
    
//hamgiin baga utgatai node-iig ustgana
static Elm *delete_min(Elm *h) {
        if (h->L == NULL) {
                free(h);
                return NULL;
        }
        if (!is_red(h->L) && !is_red(h->L->L))
                h = move_red_left(h);
        h->L = delete_min(h->L);
        return fix_up(h);
}

/*
  Хоёр оюутны мэдээллийн хооронд нь харьцуулах функц
*/
int less(const Student *a, const Student *b)
{
	return strcmp(a->id, b->id)<0; //a n baga bol 1, ugui bol 0-g butsaana
}

//node-iig modond oruulna
static Elm *insert(Elm *h, const Student *px) {
        //shine node uusgene
        if (h == NULL) {
                Elm *q = (Elm *)malloc(sizeof(Elm));
                if (!q) exit(1); // Exit on malloc failure
                q->x = *px;
                q->color = RED;
                q->L = q->R = NULL;
                return q;
        }
        //id haritsuulj zuun esvel baruun tiish orohiig togtooj insert hiine
        if (less(px, &h->x))
                h->L = insert(h->L, px);
        else if (less(&h->x, px))
                h->R = insert(h->R, px);
        else //tentsuu bol utgiig shinechilne
                h->x = *px;  // update value
        
        //tentsverjuulne
        if (is_red(h->R) && !is_red(h->L)) h = rotate_left(h);
        if (is_red(h->L) && is_red(h->L->L)) h = rotate_right(h);
        if (is_red(h->L) && is_red(h->R)) flip_colors(h);
    
        return h;
}
    
//todorhoi id-tai node-iig ustgana
static Elm *delete_node(Elm *h, const char id[]) {
        if (!h) return NULL;
    
        //zuun salaa ruu orj haina
        if (strcmp(id, h->x.id) < 0) {
                if (h->L) {
                        if (!is_red(h->L) && !is_red(h->L->L))
                        h = move_red_left(h);
                        h->L = delete_node(h->L, id);
                }
        } else { 
                if (is_red(h->L))
                        h = rotate_right(h);
                if (strcmp(id, h->x.id) == 0 && h->R == NULL) {
                        free(h);
                        return NULL;
                }
                if (h->R) {
                        if (!is_red(h->R) && !is_red(h->R->L))
                        h = move_red_right(h);
                        if (strcmp(id, h->x.id) == 0) {
                        Elm *min = min_node(h->R);
                        h->x = min->x;
                        h->R = delete_min(h->R);
                        } else {
                        h->R = delete_node(h->R, id);
                        }
                }
        }
        return fix_up(h);
}
    
//todorhoi id-g haij olno
static Elm *search(Elm *h, const char id[]) {
        while (h) {
                int cmp = strcmp(id, h->x.id);
                if (cmp < 0)
                        h = h->L;
                else if (cmp > 0)
                        h = h->R;
                else
                        return h;
        }
        return NULL;
}

/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
  Хэрэв мод тэнцвэрээ алдсан бол тохирох тэнцвэржүүлэх үйлдлүүдийг хийнэ.
 */
void rb_put(RBT *ptree, const Student *px){
        if (!ptree) return;
        ptree->root = insert(ptree->root, px);
        ptree->root->color = BLACK;
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *rb_get(const RBT *ptree, const char id[])
{
        if (!ptree) return NULL;
        return search(ptree->root, id);
}

/*
  Устгах функц: ТМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
  Хэрэв мод тэнцвэрээ алдсан бол тохирох тэнцвэржүүлэх үйлдлүүдийг хийнэ.
 */
void rb_del(RBT *ptree, const char id[])
{
        if (!ptree || !ptree->root) return;
        ptree->root = delete_node(ptree->root, id);
        if (ptree->root) ptree->root->color = BLACK;
}

void print(Elm *p)
{
	if (p){
		printf("%s %s %d %.1f\n", p->x.name, p->x.id, p->x.age, p->x.gpa);
        }
	else{
		printf("None\n");
        }
}
