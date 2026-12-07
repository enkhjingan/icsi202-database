#include "DS.h"

//shineer Elm uusgeh funkts
Elm *createElm(int x){
        Elm *newNode=(Elm*)malloc(sizeof(Elm));
        if (newNode==NULL) {
                fprintf(stderr, "Sanakh oin aldaa: shine node uusgej chadsangui\n");
                exit(EXIT_FAILURE); //programm shuud zogsno
        }
        newNode->x=x;
        newNode->height=1;
        newNode->len=1;
        newNode->L=NULL;
        newNode->R=NULL;
        return newNode;
}

//node iin unduriig butsaah funkts
int height(Elm* node){
        if(node==NULL){ //herev node null utgatai bol 0iig butsaana
                return 0;
        }
        return node->height;
}

//jishih funkts
int max(int a, int b){
        return a>b ? a:b; //a, b giin ali ihiig butsaana
}

//baruun tiish erguuleh funkts, zuun tiish hazaisn modiig tentsverjuuleh
Elm* rightRotate(Elm* y){ //y n erguuleh gej baigaa oroi
        Elm* x=y->L; //y-n zuun huuhdiig x gej nerleed onoono
        Elm* T2=x->R; //x-n baruun modiig hadgalna

        x->R=y; //x-n baruun huuhdiig y bolgono
        y->L=T2; //y-n zuun huuhdiig T2 bolgono

        //undriig shinechilsen
        y->height=max(height(y->L), height(y->R))+1;
        x->height=max(height(x->L), height(x->R))+1;

        //len-g dahij tootsno
        y->len = 1 + (y->L ? y->L->len : 0) + (y->R ? y->R->len : 0); //y-n L baival len-g n butsaah, bhgu bol 0geh maygaar yvna
        x->len = 1 + (x->L ? x->L->len : 0) + (x->R ? x->R->len : 0);

        return x; //shine root-g butsaana
}

//zuun tiish erguuleh funkts, baruun tiish hazaisn modiig tentsverjuuleh
Elm* leftRotate(Elm* x){ //y n erguuleh gej baigaa oroi
        Elm* y=x->R; //x-n baruun huuhdiig y gej nerleed onoono
        Elm* T2=y->L; //y-n zuun modiig hadgalna

        y->L=x; //y-n baruun huuhdiig y bolgono
        x->R=T2; //x-n zuun huuhdiig T2 bolgono

        //undriig shinechilsen
        x->height=max(height(x->L), height(x->R))+1;
        y->height=max(height(y->L), height(y->R))+1;

        //len-g dahij tootsno
        x->len = 1 + (x->L ? x->L->len : 0) + (x->R ? x->R->len : 0);
        y->len = 1 + (y->L ? y->L->len : 0) + (y->R ? y->R->len : 0); //y-n L baival len-g n butsaah, bhgu bol 0geh maygaar yvna

        return y; //shine root-g butsaana
}

//tuhain node iin balancetai esehiig L, R huuhdiin undrin zuruug butsaaj avah
int getBalance(Elm* node){
        if(node==NULL){
                return 0;
        }
        return height(node->L)-height(node->R);
}

//utgiig modond oruulna mun tentsverjuulne
Elm* avl_putHelper(Elm* node, int x){
        if(node==NULL){
                return createElm(x); //node null bvl shineer elm uusgene
        }
        
        if(x<node->x){
                node->L=avl_putHelper(node->L, x); //zuun tiishe 
        }
        else if(x>node->x){
                node->R=avl_putHelper(node->R, x); //baruun tiishe
        }
        else{
                return node; //utga davhardsn tul yu ch hiihgui
        }

        //undur shinechleh
        node->height= 1 + max(height(node->L), height(node->R));

        //balancelah
        int balance=getBalance(node);

        //4 nuhtsuld shalgah LL, RR, LR, RL
        if(balance>1 && x<node->L->x)
                return rightRotate(node);

        if(balance<-1 && x>node->R->x)
                return leftRotate(node);

        if(balance>1 && x>node->L->x) {
                node->L=leftRotate(node->L);
                return rightRotate(node);
        }

        if(balance<-1 && x<node->R->x) {
                node->R=rightRotate(node->R);
                return leftRotate(node);
        }

        // len shinechleh
        node->len = 1 + (node->L ? node->L->len : 0) + (node->R ? node->R->len : 0);
        return node;
}

/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Оруулахдаа хоёртын хайлтын модны зарчмаар оруулах бөгөөд оруулсан
  байрлалаас дээшхи өвөг эцгийн `len`, `height` утгууд өөрчлөгдөнө.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
  Хэрэв мод тэнцвэрээ алдсан бол тохирох тэнцвэржүүлэх үйлдлүүдийг хийнэ.
 */
void avl_put(AVL *ptree, int x)
{
        if(ptree->root==NULL){
                ptree->root=createElm(x); //herev ptree-d anhnii utgiig nemeh bol shineer nemnee
        }
        else{
                ptree->root=avl_putHelper(ptree->root, x); //utgiig modond oruulna
        }
}

//node-oos x utgiig hailt hiih funkts
Elm* avl_getHelper(Elm* node, int x) {
        if(node==NULL || node->x==x){
                return node; //x oldvol butsaana
        }

        if(node->x<x){ //haij bui utga node-s ih baval
                return avl_getHelper(node->R, x); //node-n baruun modnoos haina
        }

        return avl_getHelper(node->L, x); //esregeeree bol node-n zuun modnoos haina
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *avl_get(const AVL *ptree, int x)
{
        return avl_getHelper(ptree->root, x); //undesnees ehelj haina
}

//ustgahad tuslah funkts
Elm* avl_delHelper(Elm* root, int x) {
        if(root==NULL){ //undes n hooson tul baihgui gsn ug
                return root;
        }

        if(x<root->x){ //haisan utga root deh utgaas baga tul zuun modnoos haina
                root->L=avl_delHelper(root->L, x);
        }
        else if(x>root->x){ //esreg
                root->R=avl_delHelper(root->R, x);
        }
        else{
                // ustgahaar haij bui node oldson bol
                if(root->L==NULL || root->R==NULL){
                        Elm* temp = root->L ? root->L : root->R;
                        free(root);
                        return temp; //neg tal n esvel hoyul null baij bolno
                }

                //hoyr huuhedtei bol baruun ded modnoos hamgiin bagiig avj solino
                Elm* temp=root->R;
                while(temp->L!=NULL){
                        temp=temp->L;
                }
                root->x=temp->x;
                root->R=avl_delHelper(root->R, temp->x);
        }

        //undur shinechleh
        root->height= 1 + max(height(root->L), height(root->R));

        //balancelah
        int balance=getBalance(root);

        //4 nuhtsuld shalgah
        if(balance>1 && getBalance(root->L)>=0){
                return rightRotate(root);
        }
        if(balance>1 && getBalance(root->L)<0){
                root->L=leftRotate(root->L);
                return rightRotate(root);
        }
        if(balance<-1 && getBalance(root->R)<=0){
                return leftRotate(root);
        }
        if(balance<-1 && getBalance(root->R)>0){
                root->R=rightRotate(root->R);
                return leftRotate(root);
        }

        // len shinechleh
        root->len = 1 + (root->L ? root->L->len : 0) + (root->R ? root->R->len : 0);
        return root;
}

/*
  Устгах функц: ТМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
  Хэрэв мод тэнцвэрээ алдсан бол тохирох тэнцвэржүүлэх үйлдлүүдийг хийнэ.
 */
void avl_del(AVL *ptree, int x)
{
        if(ptree->root == NULL){
                return;
        }
        ptree->root=avl_delHelper(ptree->root, x);
}

/*
  Хамгийн багыг устгах функц: ТМноос хамгийг бага утгыг нь устгах функц.
  Устгасан утгыг буцаана.
  Хэрэв мод тэнцвэрээ алдсан бол тохирох тэнцвэржүүлэх үйлдлүүдийг хийнэ.
 */
int avl_delMin(AVL *ptree)
{
        if(ptree->root==NULL){
                return -1; //hooson mod
        }

        //hamgiin baga utgatai node-g olno
        Elm* current = ptree->root;
        while(current->L!=NULL){ //zuun mod n hooson bish baival
                current=current->L;
        }
        int minVal=current->x; //hamgiin baga utga

        //avl_delHelper funkts ashigal hamgiin bagiig ustgana
        ptree->root = avl_delHelper(ptree->root, minVal);

        return minVal;
}

//inorder daraallaar hevleh
void avl_inorderHelper(const Elm* node){
        if(node!=NULL){
                avl_inorderHelper(node->L);
                printf("%d %d %d\n", node->x, node->len, node->height);
                avl_inorderHelper(node->R);
        }
}

/*
  ТМыг inorder дарааллаар, нэг мөрөнд нэг утга хэвлэнэ.
 */
void avl_inorder(const AVL *ptree)
{
        avl_inorderHelper(ptree->root);
}

//tuhain node-s ehtei ded modnii len butsaah funkts
int avl_sizeHelper(const Elm* node, int x){
        if(node==NULL){
                return -1;
        }

        if(node->x==x){
                return node->len;
        }
        else if(x<node->x){
                return avl_sizeHelper(node->L, x);
        }
        else{
                return avl_sizeHelper(node->R, x);
        }
}

/*
  ТМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модонд хэдэн орой байгааг олж буцаана.
  Олдохгүй бол -1-ийг буцаана.
 */
int avl_size(const AVL *ptree, int x)
{
        return avl_sizeHelper(ptree->root, x);
}

//tuhain node-s ehtei ded modnii undriig butsaah funkts
int avl_heightHelper(const Elm* node, int x){
        if(node==NULL){
                return -1;
        }

        if(node->x==x){
                return node->height;
        }
        else if(x<node->x){
                return avl_heightHelper(node->L, x);
        }
        else{
                return avl_heightHelper(node->R, x);
        }
}

/*
  ТМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модны өндөр хэд байгааг олж буцаана. Олдохгүй бол -1-ийг буцаана.
 */
int avl_height(const AVL *ptree, int x)
{
        return avl_heightHelper(ptree->root, x);
}
