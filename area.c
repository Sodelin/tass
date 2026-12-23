// SPDX-License-Identifier: MIT
// Streaming integer path reader for trusted type.c output only. Link with GMP.
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <gmp.h>
typedef struct {mpz_t x,y;} Point;
static void coord(FILE *f,mpz_t n){
 int c;do c=getc(f);while(isspace(c));
 if(!isdigit(c)||ungetc(c,f)==EOF||!mpz_inp_str(n,f,10))exit(4);
}
static void point(FILE *f,Point *p){coord(f,p->x);coord(f,p->y);}
static void add(mpz_t sum,mpz_t tmp,Point *p,Point *q,unsigned weight){
 mpz_mul(tmp,p->x,q->y);mpz_submul(tmp,p->y,q->x);
 mpz_addmul_ui(sum,tmp,weight);
}
static void path(FILE *f,mpz_t total){
 Point ps[5],*a=ps,*b=ps+1,*c=ps+2,*d=ps+3,*start=ps+4;
 for(int i=0;i<5;i++)mpz_inits(ps[i].x,ps[i].y,NULL);
 mpz_t sum,tmp;mpz_inits(sum,tmp,NULL);
 int active=0,op=0;
 for(;;){
 int ch=getc(f);
 if(ch==EOF)exit(5);
 if(ch=='"')break;
 if(isspace(ch))continue;
 if(isalpha(ch))op=ch;
 else if(!isdigit(ch)||ungetc(ch,f)==EOF)exit(5);
 if(op=='M'){
 if(active)exit(5);
 point(f,a);mpz_set(start->x,a->x);mpz_set(start->y,a->y);
 active=1;op='L';continue;
 }
 if(!active)exit(5);
 if(op=='Z'){add(sum,tmp,a,start,10);active=0;op=0;}
 else if(op=='L'){point(f,b);add(sum,tmp,a,b,10);Point *p=a;a=b;b=p;}
 else if(op=='C'){
 point(f,b);point(f,c);point(f,d);
 add(sum,tmp,a,b,6);add(sum,tmp,a,c,3);add(sum,tmp,a,d,1);
 add(sum,tmp,b,c,3);add(sum,tmp,b,d,3);add(sum,tmp,c,d,6);
 Point *p=a;a=d;d=p;
 }else exit(6);
 }
 if(active||getc(f)!='/'||getc(f)!='>')exit(7);
 mpz_abs(sum,sum);mpz_add(total,total,sum);
 mpz_clears(sum,tmp,NULL);
 for(int i=0;i<5;i++)mpz_clears(ps[i].x,ps[i].y,NULL);
}
static void measure(mpz_t total,const char *name){
 FILE *f=fopen(name,"rb");if(!f)exit(2);
 const char key[]="<path d=\"";size_t k=0;
 int ch;
 while((ch=getc(f))!=EOF){
 if(ch==key[k])k++;else k=ch=='<';
 if(k==sizeof key-1){path(f,total);k=0;}
 }
 if(ferror(f)||!mpz_sgn(total)||fclose(f))exit(8);
}
int main(int argc,char **argv){
 if(argc!=3)return 2;
 mpz_t a,b,g,x,y;mpz_inits(a,b,g,x,y,NULL);
 measure(a,argv[1]);measure(b,argv[2]);mpz_gcd(g,a,b);
 mpz_divexact(x,a,g);mpz_divexact(y,b,g);
 gmp_fprintf(stderr,"source %Zd/20 target %Zd/20 width multiplier %Zd/%Zd\n",a,b,x,y);
 gmp_printf("theorem equalArea : Nat.mul %Zd %Zd = Nat.mul %Zd %Zd := Eq.refl _\n#print equalArea\n#print axioms equalArea\n",b,x,a,y);
 mpz_clears(a,b,g,x,y,NULL);
 return fflush(stdout)||ferror(stdout);
}
