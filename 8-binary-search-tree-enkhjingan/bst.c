#include "DS.h"

//shineer zangilaa uusgej tuund utga onooh funkts
Elm *createNode(int x){
        Elm *newNode=(Elm*)malloc(sizeof(Elm));
        if(newNode!=NULL){
                newNode->x=x;
                newNode->L=newNode->R=NULL;
                newNode->len=1;
                newNode->height=1;
        }
        return newNode;
}

//zangilaand uurchlult oruulah funkts
void updateNode(Elm *node){
        //node left childtei esehiig shalgaj left childiin unduriig onoono 
        int leftHeight=(node->L) ? node->L->height : 0;
        //node right childtei bol unduriig n onoono
        int rightHeight = (node->R) ? node->R->height : 0;

        //zuun ba baruun modnuudiin urtiig nemeh
        node->len = 1 + ((node->L) ? node->L->len : 0) + ((node->R) ? node->R->len : 0);
        //hemgiin ih undurtei huuhed modnii undur deer 1iig nemj ugnu
        node->height = 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);
}

Elm *bs_put_recursive(Elm *node, int x){
        if(node==NULL){
                return createNode(x); //herev tuhain zaaj bui modondahi zangilaa NULL bvl shineer zangilaa uusgene
        }
        if(x<node->x){
                node->L=bs_put_recursive(node->L, x);
        }
        else if(x>node->x){
                node->R=bs_put_recursive(node->R, x);
        }
        updateNode(node);
        return node;
}

/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Оруулахдаа хоёртын хайлтын модны зарчмаар оруулах бөгөөд оруулсан
  байрлалаас дээшхи өвөг эцгийн `len`, `height` утгууд өөрчлөгдөнө.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
 */
void bs_put(BST *ptree, int x)
{
        ptree->root=bs_put_recursive(ptree->root, x);
}

Elm *bs_get_recursive(const Elm *node, int x){
        if(node==NULL || node->x==x){
                return(Elm*)node;
        }
        if(x<node->x){
                return bs_get_recursive(node->L, x);
        }
        else{
                return bs_get_recursive(node->R, x);
        }
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *bs_get(const BST *ptree, int x)
{
        return bs_get_recursive(ptree->root, x);
}

Elm *bs_del_recursive(Elm *node, int x){
        if(node==NULL){
                return node;
        }
        if(x<node->x){
                node->L=bs_del_recursive(node->L, x);
        }
        else if(x>node->x){
                node->R=bs_del_recursive(node->R, x);
        }
        else{
                if(node->L==NULL){
                        Elm *temp=node->R;
                        free(node);
                        return temp;
                }
                else if(node->R==NULL){
                        Elm *temp=node->L;
                        free(node);
                        return temp;
                }
                Elm *temp=node->R;
                while(temp->L!=NULL){
                        temp=temp->L;
                }
                node->x=temp->x;
                node->R=bs_del_recursive(node->R, temp->x);
        }
        updateNode(node);
        return node;
}

/*
  Устгах функц: ХХМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
 */
void bs_del(BST *ptree, int x)
{
        ptree->root=bs_del_recursive(ptree->root, x);
}

Elm *bs_delMin_recursive(Elm *node){
        if(node->L==NULL){
                Elm *temp=node->R;
                free(node);
                return(temp);
        }
        node->L=bs_delMin_recursive(node->L);
        updateNode(node);
        return node;
}

/*
  Хамгийн багыг устгах функц: ХХМноос хамгийг бага утгыг нь устгах функц.
  Устгасан утгыг буцаана.
 */
int bs_delMin(BST *ptree)
{
        if(ptree->root==NULL){
                return -1;
        }
        int minValue=ptree->root->x;
        ptree->root=bs_delMin_recursive(ptree->root);
        return minValue;
}

void bs_inorder_recursive(const Elm *node){
        if(node!=NULL){
                bs_inorder_recursive(node->L);
                printf("%d %d %d\n", node->x, node->len, node->height);
                bs_inorder_recursive(node->R);
        }
}

/*
  ХХМыг inorder дарааллаар, нэг мөрөнд нэг утга хэвлэнэ.
 */
void bs_inorder(const BST *ptree)
{
        bs_inorder_recursive(ptree->root);
}

int bs_rank_recursive(const Elm *node, int x){
        if(node==NULL){
                return 0;
        }
        if(x==node->x){
                return (node->L) ? node->L->len : 0;
        }
        else if(x<node->x){
                return bs_rank_recursive(node->L, x);
        }
        else{
                return 1+((node->L) ? node->L->len : 0)+bs_rank_recursive(node->R, x);
        }
}

/*
  ХХМноос `x` утгаас эрс бага буюу тэнцүү байх хэдэн орой байгааг олж буцаана.
  Өөрөөр хэлбэл хоёртын хайлтын модны утгуудыг өсөх дарааллаар байрлуулбал
  `x`-ийг оролцуулаад өмнө хэдэн тоо байх вэ? гэсэн үг.
  `x` утга заавал модонд байх албагүй.
 */
int bs_rank(const BST *ptree, int x)
{
        return bs_rank_recursive(ptree->root, x);
}

int bs_size_recursive(const Elm *node, int x){
        if(node==NULL){
                return -1;
        }
        if(x==node->x){
                return node->len;
        }
        else if(x<node->x){
                return bs_size_recursive(node->L, x);
        }
        else{
                int rightSize=bs_size_recursive(node->R, x);
                return (rightSize!=-1) ? (1+((node->L) ? node->L->len :0) +rightSize) :-1;
        }
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модонд хэдэн орой байгааг олж буцаана.
  Олдохгүй бол -1-ийг буцаана.
 */
int bs_size(const BST *ptree, int x)
{
        return bs_size_recursive(ptree->root, x);
}

Elm *bs_floor_recursive(const Elm *node, int x, Elm *result){
        if(node==NULL){
                return result;
        }
        if(x==node->x){
                return (Elm*)node;
        }
        else if(x<node->x){
                return bs_floor_recursive(node->L, x, result);
        }
        else{
                result=(Elm*)node;
                return bs_floor_recursive(node->R, x, result);
        }
}

/*
  XXMноос `x`-ээс бага буюу тэнцүү байх хамгийн их утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_floor(const BST *ptree, int x)
{
        return bs_floor_recursive(ptree->root, x, NULL);
}

Elm *bs_ceiling_recursive(const Elm *node, int x, Elm *result){
        if(node==NULL){
                return result;
        }
        if(x==node->x){
                return (Elm*)node;
        }
        else if(x<node->x){
                result=(Elm*)node;
                return bs_ceiling_recursive(node->L, x, result);
        }
        else{
                return bs_ceiling_recursive(node->R, x, result);
        }
}

/*
  XXMноос `x`-ээс их буюу тэнцүү байх хамгийн бага утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_ceiling(const BST *ptree, int x)
{
        return bs_ceiling_recursive(ptree->root, x, NULL);
}

int bs_height_recursive(const Elm *node, int x){
        if(node==NULL){
                return -1;
        }
        if(x==node->x){
                return node->height;
        }
        else if(x<node->x){
                return bs_height_recursive(node->L, x);
        }
        else{
                return bs_height_recursive(node->R, x);
        }
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модны өндөр хэд байгааг олж буцаана. Олдохгүй бол -1-ийг буцаана.
 */
int bs_height(const BST *ptree, int x)
{
        return bs_height_recursive(ptree->root, x);
}
