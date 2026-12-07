#include "DS.h"

/*
  p-ийн зааж буй CBTree-д x утгыг оруулна
*/
void cb_push(CBTree *p, int x)
{
        p->tree.a[p->tree.len]=x;
        p->tree.len++;
}

/*
  p-ийн зааж буй CBTree-д idx индекстэй оройны зүүн хүүгийн индексийг буцаана.
  Зүүн хүү байхгүй бол -1 буцаана.
*/
int cb_left(const CBTree *p, int idx)
{
        int left_idx=2*idx+1;
        if(left_idx<p->tree.len){
                return left_idx;
        }
        return -1;
}

/*
  p-ийн зааж буй CBTree-д idx индекстэй оройны баруун хүүгийн индексийг буцаана.
  Баруун хүү байхгүй бол -1 буцаана.
*/
int cb_right(const CBTree *p, int idx)
{
        int right_idx=2*idx+2;
        if(right_idx<p->tree.len){
                return right_idx;
        }
        return -1;
}

/*
  p-ийн зааж буй CBTree-с x тоог хайн
  хамгийн эхэнд олдсон индексийг буцаана.
  Олдохгүй бол -1 утгыг буцаана.
*/
int cb_search(const CBTree *p, int x)
{
        for(int i=0; i<p->tree.len; i++){
                if(p->tree.a[i]==x){
                        return i;
                }
        }
        return -1;
}

/*
  p-ийн зааж буй CBTree-д idx индекстэй зангилаанаас дээшхи бүх өвөг эцэгийг олох үйлдлийг хийнэ.
  Тухайн орой өөрөө өвөг эцэгт орохгүй.
  Өвөг эцэг бүрийг нэг шинэ мөрөнд хэвлэнэ. Өвөг эцэгийг доороос дээшхи дарааллаар хэвлэнэ.
*/
void cb_ancestors(const CBTree *p, int idx)
{
        while (idx>0){
                idx=(idx-1)/2;
                printf("%d\n", p->tree.a[idx]);
                if(idx==0){
                        break;
                }
        }
        
}

/*
  p-ийн зааж буй CBTree-ийн өндрийг буцаана
*/
int cb_height(const CBTree *p)
{
        if(p->tree.len==0){
                return 0;
        }
        int height=0;
        int i=p->tree.len;
        while(i>0){
                i/=2;
                height++;
        }
        return height;
}

/*
  p-ийн зааж буй CBTree-д idx оройны ах, дүү оройн дугаарыг буцаана.
  Тухайн оройн эцэгтэй адил эцэгтэй орой.
  Ах, дүү нь байхгүй бол -1-г буцаана.
*/
int cb_sibling(const CBTree *p, int idx)
{
        if(idx==0 || idx>=p->tree.len){
                return -1;
        }
        int parent_idx=(idx-1)/2;
        int left=2*parent_idx+1;
        int right=2*parent_idx+2;

        if(left==idx && right<p->tree.len){
                return right;
        }
        if(right==idx){
                return left;
        }
        return -1;
}

/*
  p-ийн зааж буй CBTree-г idx дугаартай зангилаанаас эхлэн preorder-оор хэвлэ.
  Орой бүрийг нэг шинэ мөрөнд хэвлэнэ.
*/
void cb_preorder(const CBTree *p, int idx)
{
        if(p==NULL || idx>=p->tree.len){
                return;
        }
        int left=cb_left(p, idx);
        int right=cb_right(p, idx);
        printf("%d\n", p->tree.a[idx]);
        if(left!=-1){
                cb_preorder(p, left);
        }
        if(right!=-1){
                cb_preorder(p, right);
        }
}

/*
  p-ийн зааж буй CBTree-г idx дугаартай зангилаанаас эхлэн in-order-оор хэвлэ.
  Орой бүрийг нэг шинэ мөрөнд хэвлэнэ.
*/
void cb_inorder(const CBTree *p, int idx)
{
        if(p==NULL || idx>=p->tree.len){
                return;
        }
        int left=cb_left(p, idx);
        int right=cb_right(p, idx);
        if(left!=-1){
                cb_inorder(p, left);
        }
        printf("%d\n", p->tree.a[idx]);
        if(right!=-1){
                cb_inorder(p, right);
        }
}

/*
  p-ийн зааж буй CBTree-г idx дугаартай зангилаанаас эхлэн post-order-оор хэвлэ.
  Орой бүрийг нэг шинэ мөрөнд хэвлэнэ.
 */
void cb_postorder(const CBTree *p, int idx)
{
        if(p==NULL || idx>=p->tree.len){
                return;
        }
        int left=cb_left(p, idx);
        int right=cb_right(p, idx);
        if(left!=-1){
                cb_postorder(p, left);
        }
        if(right!=-1){
                cb_postorder(p, right);
        }
        printf("%d\n", p->tree.a[idx]);
}

/*
  p-ийн зааж буй CBTree-с idx дугаартай зангилаанаас доошхи бүх навчийг олно.
  Навч тус бүрийн утгыг шинэ мөрөнд хэвлэнэ.
  Навчыг зүүнээс баруун тийш олдох дарааллаар хэвлэнэ.
*/
void cb_leaves(const CBTree *p, int idx)
{
        if(p==NULL || idx>=p->tree.len){
                return;
        }
        int left=cb_left(p, idx);
        int right=cb_right(p, idx);

        if(left==-1 && right==-1) {
        printf("%d\n", p->tree.a[idx]);
        return;
        }
        if(left!=-1) {
                cb_leaves(p, left);
        }
        if(right!=-1){
                cb_leaves(p, right);
        }
}

/*
  p-ийн зааж буй CBTree-д idx индекстэй оройноос доошхи бүх үр садыг хэвлэнэ.
  Тухайн орой өөрөө үр сад болохгүй.
  Үр, сад бүрийг нэг шинэ мөрөнд хэвлэнэ. Үр садыг pre-order дарааллаар хэлэх ёстой.
*/
void cb_descendants(const CBTree *p, int idx)
{
        if(idx>=p->tree.len){
                return;
        } 
        int left=cb_left(p, idx);
        int right=cb_right(p, idx);

        if(left!=-1){
                printf("%d\n", p->tree.a[left]);
                cb_descendants(p, left);
        }
        if(right!=-1){
                printf("%d\n", p->tree.a[right]);
                cb_descendants(p, right);
        }
}


/*
  p-ийн зааж буй Tree-д хэдэн элемент байгааг буцаана.
  CBTree-д өөрчлөлт оруулахгүй.
*/
int cb_size(const CBTree *p)
{
        return p->tree.len;
}


/*
  p-ийн зааж буй CBTree-д x утгаас үндэс хүртэлх оройнуудын тоог буцаана.
  x тоо олдохгүй бол -1-г буцаана.
*/
int cb_level(const CBTree *p, int x)
{
        int idx=cb_search(p,x);
        if(idx==-1){
                return -1;
        }
        int level=0;
        while (idx>0){
                idx=(idx-1)/2;
                level++;
        }
        return level;
}

