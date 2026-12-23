// SPDX-License-Identifier: MIT
// TASS 1, frame profile. No floating point in time or placement conversion.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
static int row,frames,objects,rounded,exact;
static long long hz,lead,slack=LLONG_MAX;
static FILE *dst,*proof;
static void fail(const char *reason){
    fprintf(stderr,"line %d: %s\n",row,reason); exit(2);
}
static char *skip(char *p){while(*p==' '||*p=='\t')p++;return p;}
static long long num(char **p,long long min,long long max){
    char *s=skip(*p),*e;errno=0;
    long long x=strtoll(s,&e,10);
    if(e==s||errno||x<min||x>max||(*e&&*e!=' '&&*e!='\t'))fail("bad integer or out of range");
    *p=e;return x;
}
static unsigned color(char **p){
    char *s=skip(*p);
    if(strspn(s,"0123456789ABCDEFabcdef")!=6||(s[6]&&s[6]!=' '&&s[6]!='\t'))fail("expected RRGGBB");
    unsigned rgb=(unsigned)strtoul(s,NULL,16);*p=s+6;
    return ((rgb&255)<<16)|(rgb&65280)|(rgb>>16);
}
static void end(char *p){if(*skip(p))fail("trailing data");}
static void stamp(long long cs){
    fprintf(dst,"%lld:%02lld:%02lld.%02lld",cs/360000,cs/6000%60,cs/100%60,cs%100);
}
static void decimal(int m){
    if(m<0){fputc('-',dst);m=-m;}
    fprintf(dst,"%d.%03d",m/1000,m%1000);
}
static void header(int w,int h){
    fprintf(dst,"[Script Info]\nScriptType: v4.00+\nPlayResX: %d\nPlayResY: %d\n"
        "ScaledBorderAndShadow: yes\nWrapStyle: 2\n\n[V4+ Styles]\n"
        "Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n"
        "Style: Surface,Arial,48,&H00FFFFFF,&H00FFFFFF,&H00171117,&H00241315,-1,0,0,0,100,100,0,0,1,0,0,2,0,0,0,1\n\n"
        "[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n",w,h);
}
static void prefix(int layer,long long start,long long stop,int x,int y){
    fprintf(dst,"Dialogue: %d,",layer);stamp(start);fputc(',',dst);stamp(stop);
    fprintf(dst,",Surface,,0,0,0,,{\\pos(%d,%d)\\bord0\\shad0",x,y);
}
static void boundary(long long prev,long long t,long long cs){
    long long early=100*t-cs*hz,margin=cs*hz-prev*100;
    if(early<0||early>=hz||margin<=0)fail("ASS cannot isolate this frame");
    if(exact&&early)fail("ASS cannot represent this exact timestamp");
    if(early>lead)lead=early;
    if(margin<slack)slack=margin;
    if(early)rounded++;
}
#include "certificate.h"
static void read_scene(FILE *in){
    char line[8192];int w=0,h=0,items=0;long long a=0,b=0,prev=-1,last=-1;
    while(fgets(line,sizeof line,in)){
        row++;
        if(!strchr(line,'\n')&&!feof(in))fail("line too long");
        line[strcspn(line,"\r\n")]=0;
        char *p=skip(line);
        if(!*p||*p=='#')continue;
        if(!hz){
            if(strncmp(p,"TASS 1 ",7))fail("expected TASS 1");
            p+=7;w=(int)num(&p,1,32768);h=(int)num(&p,1,32768);
            hz=num(&p,1,1000000000);end(p);header(w,h);continue;
        }
        char kind=*p++;
        if(*p!=' '&&*p!='\t')fail("missing separator");
        if(kind=='F'){
            if(frames&&!items)fail("empty frame");
            long long u=num(&p,-hz,36000*hz);
            long long t=num(&p,0,36000*hz-1);
            long long v=num(&p,1,36000*hz-1);end(p);
            if(!(u<t&&t<v)||t<last||(last>=0&&((t==last&&u!=prev)||(t>last&&u<last))))fail("inconsistent frame order");
            a=t*100/hz;b=v*100/hz;
            boundary(u,t,a);boundary(t,v,b);
            frames++;items=0;last=v;prev=t;
            if(proof)cert_frame(u,t,v,a,b);
            continue;
        }
        if(!frames)fail("missing frame");
        int x=(int)num(&p,0,w-1);
        int y=(int)num(&p,0,h-1);
        if(kind=='R'){
            int width=(int)num(&p,1,w-x);
            int height=(int)num(&p,1,h-y);
            unsigned fill=color(&p);
            int blur=(int)num(&p,0,10000);end(p);
            prefix(1,a,b,x,y);
            fputs("\\an7\\blur",dst);decimal(blur);
            fprintf(dst,"\\1c&H%06X&\\p1}m 0 0 l %d 0 %d %d 0 %d\n",fill,width,width,height,height);
        }else if(kind=='T'){
            int size=(int)num(&p,1,2048);
            int scale=(int)num(&p,1,1000);
            int angle=(int)num(&p,-360000,360000);
            unsigned ink=color(&p);
            int blur=(int)num(&p,0,10000);
            int relief=(int)num(&p,0,1);
            p=skip(p);if(!*p||strpbrk(p,"{}"))fail("empty or unsafe text");
            for(char *q=p;*q;q++)if(*q=='\\'&&q[1]!='N')fail("only hard breaks allowed");
            prefix(relief?3:2,a,b,x,y);
            fprintf(dst,"\\an5\\fn%s\\fs%d\\fscx%d\\b1\\frz",relief?"Arial Black":"Arial",size,scale);
            decimal(angle);fputs("\\blur",dst);decimal(blur);
            if(relief)fprintf(dst,"\\bord2\\shad5\\4c&H251235&\\3c&H%06X&",ink);
            fprintf(dst,"\\1c&H%06X&}%s\n",ink,p);
        }else fail("unknown object");
        items++;objects++;
    }
    if(ferror(in)||!frames||!items)fail("empty or unreadable input");
}
int main(int argc,char **argv){
    if(argc>1&&!strcmp(argv[1],"--exact")){exact=1;argv++;argc--;}
    if(argc<2||argc>3)fail("usage: tass [--exact] file.tass [Proof.lean] > result.ass");
    FILE *in=fopen(argv[1],"rb");if(!in)fail("input unavailable");
    dst=tmpfile();if(!dst)fail("cannot stage output");
    if(argc==3){proof=tmpfile();if(!proof)fail("cannot stage proof");cert_header();}
    read_scene(in);fclose(in);
    if(ferror(dst)||fflush(dst))fail("staging failed");
    if(proof){
        if(ferror(proof)||fflush(proof))fail("proof staging failed");
        FILE *f=fopen(argv[2],"wx");if(!f)fail("use a new proof filename");
        rewind(proof);int c;while((c=fgetc(proof))!=EOF)fputc(c,f);
        if(ferror(proof)||ferror(f)||fclose(f))fail("proof write failed");
    }
    rewind(dst);int c;while((c=fgetc(dst))!=EOF)fputc(c,stdout);
    if(ferror(dst)||fflush(stdout)||ferror(stdout))fail("output failed");
    fprintf(stderr,"%d frames, %d objects, %d inexact boundary uses, max lead %lld/%lld s, min previous-frame clearance %lld/%lld s\n",frames,objects,rounded,lead,100*hz,slack,100*hz);
    return 0;
}
