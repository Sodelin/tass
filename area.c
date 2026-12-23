// SPDX-License-Identifier: MIT
// Signed Green integral, restricted to canonical type.c output, never arbitrary SVG.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct {long long x,y;} P;
static long long cross(P a,P b){return a.x*b.y-b.x*a.y;}
static long long cubic(P a,P b,P c,P d){
 return 6*cross(a,b)+3*cross(a,c)+cross(a,d)+3*cross(b,c)+3*cross(b,d)+6*cross(c,d);
}
static P point(char **q){
 char *p=*q,*end;long x=strtol(p,&end,10);if(end==p||x<0||x>1600)exit(4);
 p=end;long y=strtol(p,&end,10);if(end==p||y<0||y>560)exit(4);
 *q=end;return (P){x,y};
}
static long long measure(const char *name){
 FILE *f=fopen(name,"rb");if(!f)exit(2);
 static char buf[1048576];int paths=0;long long total=0;
 while(fgets(buf,sizeof buf,f)){
 char *q=strstr(buf,"<path d=\"");if(!q)continue;
 if(++paths>60)exit(3);
 q+=9;P start={0},a={0};long long sum=0;int active=0;char op=0;
 while(*q!='"'){
 if(isspace((unsigned char)*q)){q++;continue;}
 if(isalpha((unsigned char)*q))op=*q++;
 if(op=='M'){if(active)exit(5);start=a=point(&q);active=1;op='L';continue;}
 if(!active)exit(5);
 if(op=='Z'){sum+=10*cross(a,start);active=0;op=0;}
 else if(op=='L'){P b=point(&q);sum+=10*cross(a,b);a=b;}
 else if(op=='C'){P b=point(&q);P c=point(&q);P d=point(&q);sum+=cubic(a,b,c,d);a=d;}
 else exit(6);
 }
 if(active||strncmp(q,"\"/>",3))exit(7);
 total+=llabs(sum);
 }
 if(ferror(f)||!total)exit(8);
 fclose(f);return total;
}
int main(int argc,char **argv){
 if(argc!=3)return 2;
 long long a=measure(argv[1]),b=measure(argv[2]),g=a,h=b;
 while(h){long long k=g%h;g=h;h=k;}
 fprintf(stderr,"source %lld/20 target %lld/20 width multiplier %lld/%lld\n",a,b,a/g,b/g);
 printf("theorem equalArea : Nat.mul %lld %lld = Nat.mul %lld %lld := Eq.refl _\n#print equalArea\n#print axioms equalArea\n",b,a/g,a,b/g);
 return 0;
}
