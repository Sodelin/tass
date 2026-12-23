// SPDX-License-Identifier: MIT
// Compare numerical fields after re-reading a trusted TASS and canonical ASS pair.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int errors[8];
static const char *names[]={"timing","position","color","size","angle","blur","relief","text"};
static int millis(const char *p){
    if(!p)exit(2);
    int u,v;if(sscanf(p,"%6d.%3d",&u,&v)!=2)exit(2);
    return u*1000+(*p=='-'?-v:v);
}
static char *tag(char *p,const char *key){
    char *x=strstr(p,key);if(!x)exit(2);return x+strlen(key);
}
static void trim(char *p){p[strcspn(p,"\r\n")]=0;}
static int next(FILE *f,char *p){
    while(fgets(p,16384,f)){
        trim(p);if(!strncmp(p,"Dialogue: ",10))return 1;
    }
    return 0;
}
static int timecode(char *p){
    int h,m,s,c;if(sscanf(p,"%2d:%2d:%2d.%2d",&h,&m,&s,&c)!=4)exit(2);
    return ((h*60+m)*60+s)*100+c;
}
int main(int argc,char **argv){
    if(argc!=4){fputs("verify source.tass export.ass NewProof.lean\n",stderr);return 2;}
    FILE *src=fopen(argv[1],"r"),*dst=fopen(argv[2],"r");
    if(!src||!dst)return 2;
    char line[8192],event[16384];
    long long hz=0,a=-1,b=-1;int n=0;
    while(fgets(line,sizeof line,src)){
        trim(line);char *s=line+strspn(line," \t");
        if(!*s||*s=='#')continue;
        if(!hz){
            if(sscanf(s,"TASS 1 %*5d %*5d %10lld",&hz)!=1||hz<=0)return 2;
            continue;
        }
        if(*s=='F'){
            long long prev; if(sscanf(s,"F %15lld %15lld %15lld",&prev,&a,&b)!=3||a<0||a>=b)return 2;
            continue;
        }
        if(a<0||!next(dst,event))return 2;
        n++;
        char *start=tag(event,","),*end=tag(start,",");
        errors[0]+=timecode(start)!=100*a/hz||timecode(end)!=100*b/hz;
        int x,y,u,v,w,h,blur,angle,relief,at=0;
        unsigned rgb,r,g,blue;
        if(sscanf(tag(event,"\\pos("),"%6d,%6d",&u,&v)!=2||
           sscanf(tag(event,"\\1c&H"),"%2x%2x%2x",&blue,&g,&r)!=3)return 2;
        if(*s=='R'){
            int l,m;
            if(sscanf(s,"R %6d %6d %6d %6d %6x %6d",&x,&y,&w,&h,&rgb,&blur)!=6||
               sscanf(tag(event,"m 0 0 l "),"%6d 0 %*6d %6d",&l,&m)!=2)return 2;
            errors[3]+=w!=l||h!=m;
        }else if(*s=='T'){
            if(sscanf(s,"T %6d %6d %6d %6d %8d %6x %6d %1d %n",&x,&y,&w,&h,&angle,&rgb,&blur,&relief,&at)!=8||!at)return 2;
            int fs,scale;
            if(sscanf(tag(event,"\\fs"),"%6d",&fs)!=1||sscanf(tag(event,"\\fscx"),"%6d",&scale)!=1)return 2;
            errors[3]+=fs!=w||scale!=h;
            errors[4]+=millis(tag(event,"\\frz"))!=angle;
            errors[6]+=(strstr(event,"\\shad5")!=NULL)!=relief;
            errors[7]+=strcmp(tag(event,"}"),s+at)!=0;
        }else return 2;
        errors[1]+=x!=u||y!=v;
        errors[2]+=rgb!=((r<<16)|(g<<8)|blue);
        errors[5]+=blur!=millis(tag(event,"\\blur"));
    }
    if(!n||next(dst,event)||ferror(src)||ferror(dst))return 2;
    FILE *p=fopen(argv[3],"wx");if(!p)return 2;
    int bad=0;printf("objects %d\n",n);
    for(int i=0;i<8;i++){
        printf("%s %d\n",names[i],errors[i]);bad+=errors[i];
        fprintf(p,"theorem %s_ok : (%d : Nat) = 0 := Eq.refl _\n#print %s_ok\n#print axioms %s_ok\n",names[i],errors[i],names[i],names[i]);
    }
    return ferror(p)||fclose(p)?2:!!bad;
}

