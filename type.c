// SPDX-License-Identifier: MIT
// Local Windows vector type study. Use a font whose outlines you may use.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
#include <limits.h>
static int canvas;
static void *alloc_items(size_t count,size_t size){
 void *p=calloc(count,size);
 if(!p){perror("allocation");exit(13);}
 return p;
}
static wchar_t *input(const wchar_t *name){
 FILE *f=_wfopen(name,L"rb");
 if(!f||_fseeki64(f,0,SEEK_END))exit(14);
 long long n=_ftelli64(f);
 if(n<1||n>INT_MAX)exit(14);
 rewind(f);
 char *s=alloc_items(n+1,1);
 if(fread(s,1,n,f)!=(size_t)n||ferror(f)||fclose(f)||memchr(s,0,n))exit(14);
 while(n&&(s[n-1]=='\n'||s[n-1]=='\r'))s[--n]=0;
 wchar_t *w=alloc_items(n+1,sizeof *w);
 if(!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,(int)n,w,(int)n))exit(14);
 free(s);return w;
}
static FILE *out,*cert;
static int frames,exact,peak;
static long long hz;
static FILE *proof;
static void fail(const char *msg){fputs(msg,stderr);exit(12);}
#include "certificate.h"
static void escaped(const char *s){
 for(;*s;s++)switch(*s){case '&':fputs("&amp;",out);break;case '<':fputs("&lt;",out);break;case '>':fputs("&gt;",out);break;default:fputc(*s,out);}
}
static int outline(HDC dc,wchar_t c,int x,int drift,int rise,int hot){
 if(!BeginPath(dc)||!TextOutW(dc,0,384,&c,1)||!EndPath(dc))return 0;
 int n=GetPath(dc,NULL,NULL,0);if(n<=0)return 0;
 POINT *p=alloc_items(n,sizeof *p);BYTE *t=alloc_items(n,sizeof *t);
 if(GetPath(dc,p,t,n)!=n)return 0;
 if(peak)fprintf(out,"<g transform=\"translate(%d %d)\">",drift,-rise);
 fprintf(out,"<g fill=\"%s\"><path d=\"",hot?"#FF83AB":"#FFF3E1");
 int lo=INT_MAX,hi=-1,top=INT_MAX,bot=-1;
 for(int j=0;j<n;j++){
 if((long long)p[j].x+x>canvas||(long long)p[j].x+x<0)return 0;
 p[j].x+=x;
 lo=min(lo,p[j].x);hi=max(hi,p[j].x);top=min(top,p[j].y);bot=max(bot,p[j].y);
 int k=t[j]&~PT_CLOSEFIGURE;
 if(k==PT_MOVETO)fputc('M',out);
 else if(k==PT_LINETO)fputc('L',out);
 else if(k==PT_BEZIERTO){if(j==0||(t[j-1]&~PT_CLOSEFIGURE)!=PT_BEZIERTO)fputc('C',out);}
 else return 0;
 fprintf(out,"%ld %ld%s",p[j].x,p[j].y,t[j]&PT_CLOSEFIGURE?"Z":" ");
 }
 fputs("\"/>",out);
 free(p);free(t);
 if(lo+min(drift,0)<0||(long long)hi+max(drift,0)>canvas||top-rise<0||bot>560)return 0;
 frames++;
 compare_value(0,lo+min(drift,0),"left",1);
 compare_value(hi+max(drift,0),canvas,"right",1);
 compare_value(0,top-rise,"top",1);
 compare_value(bot,560,"bottom",1);
 if(hot&&!peak)fprintf(out,"<animateTransform attributeName=\"transform\" type=\"translate\" calcMode=\"discrete\" dur=\"5s\" keyTimes=\"0;0.28;0.36;0.44;0.52;0.68;0.76;0.84;1\" values=\"0 0;%d %d;%d %d;%d %d;%d %d;%d %d;%d %d;0 0;0 0\" fill=\"freeze\"/>",drift/4,-rise/4,drift/2,-rise/2,3*(drift/4),-3*rise/4,drift,-rise,drift/2,-rise/2,drift/4,-rise/4);
 if(peak)fputs("</g>",out);
 fputs("</g>\n",out);return 1;
}
int wmain(int argc,wchar_t **argv){
 if(argc>1&&!wcscmp(argv[1],L"--peak")){peak=1;argc--;argv++;}
 wchar_t *loaded=NULL;
 if(argc>2&&!wcscmp(argv[1],L"--file")){argc--;argv++;argv[1]=loaded=input(argv[1]);}
 if(argc<5||argc>6){fputs("type213 \"I almost said it.\" almost new.svg new.lean [font]\n",stderr);return 2;}
 size_t len=wcslen(argv[1]),count=wcslen(argv[2]);wchar_t *hit=wcsstr(argv[1],argv[2]);
 if(!hit||!count||!len||wcsstr(hit+1,argv[2]))return 3;
 HDC dc=CreateCompatibleDC(NULL);
 const wchar_t *face=argc==6?argv[5]:L"Arial";
 HFONT font=CreateFontW(-112,0,0,0,700,0,0,0,DEFAULT_CHARSET,OUT_TT_ONLY_PRECIS,0,NONANTIALIASED_QUALITY,0,face);
 if(!dc||!font)return 4;
 HGDIOBJ old=SelectObject(dc,font);SetBkMode(dc,TRANSPARENT);SetTextAlign(dc,TA_BASELINE);
 wchar_t actual[128];if(!GetTextFaceW(dc,128,actual)||_wcsicmp(face,actual))return 5;
 int width=0,*advance=alloc_items(len,sizeof *advance);
 for(size_t i=0;i<len;i++){
 wchar_t c=argv[1][i];WORD id;SIZE s;
 if(c<32||(c>=0xd800&&c<=0xdfff)||GetGlyphIndicesW(dc,&c,1,&id,GGI_MARK_NONEXISTING_GLYPHS)==GDI_ERROR||id==0xffff||!GetTextExtentPoint32W(dc,&c,1,&s)||s.cx<=0)return 6;
 if(s.cx>INT_MAX-width)return 7;
 width+=advance[i]=s.cx;
 }
 long long required=width+200LL+16LL*(count-1);
 if(required>INT_MAX)return 7;
 canvas=width<=1400&&required<=1600?1600:(int)required;
 int bytes=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,argv[1],-1,NULL,0,NULL,NULL);
 if(bytes<=0)return 8;
 char *text=alloc_items(bytes,1);if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,argv[1],-1,text,bytes,NULL,NULL))return 8;
 out=_wfopen(argv[3],L"wx");cert=_wfopen(argv[4],L"wx");if(!out||!cert)return 9;
 proof=cert;cert_header();(void)cert_frame;
 fprintf(out,"<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d 560\" role=\"img\"><title>",canvas);escaped(text);free(text);
 fputs("</title>",out);
 if(!peak)fputs("<style>@media (prefers-reduced-motion: reduce){g{transform:none!important}}</style>",out);
 fprintf(out,"<rect width=\"%d\" height=\"560\" rx=\"30\" fill=\"#181628\"/>\n",canvas);
 int x=(canvas-width)/2;
 for(size_t i=0;i<len;i++){
 int j=(int)i-(int)(hit-argv[1]),hot=j>=0&&j<(int)count;
 int drift=hot?(2*j-(int)count+1)*8:0,rise=hot?48+((j%13*11)%13)*12:0;
 if(argv[1][i]!=' '&&!outline(dc,argv[1][i],x,drift,rise,hot))return 10;
 x+=advance[i];
 }
 fputs("</svg>",out);SelectObject(dc,old);DeleteObject(font);DeleteDC(dc);
 free(advance);free(loaded);
 int bad=ferror(out)||ferror(cert);
 bad|=fclose(out)!=0;bad|=fclose(cert)!=0;return bad;
}
