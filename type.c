// SPDX-License-Identifier: MIT
// Local Windows vector type study. Use a font whose outlines you may use.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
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
 if(!BeginPath(dc)||!TextOutW(dc,x,384,&c,1)||!EndPath(dc))return 0;
 POINT p[8192];BYTE t[8192];int n=GetPath(dc,p,t,8192);if(n<=0)return 0;
 if(peak)fprintf(out,"<g transform=\"translate(%d %d)\">",drift,-rise);
 fprintf(out,"<g fill=\"%s\"><path d=\"",hot?"#FF83AB":"#FFF3E1");
 int lo=100000,hi=-1,top=100000,bot=-1;
 for(int j=0;j<n;j++){
 lo=min(lo,p[j].x);hi=max(hi,p[j].x);top=min(top,p[j].y);bot=max(bot,p[j].y);
 int k=t[j]&~PT_CLOSEFIGURE;
 if(k==PT_MOVETO)fputc('M',out);
 else if(k==PT_LINETO)fputc('L',out);
 else if(k==PT_BEZIERTO){if(j==0||(t[j-1]&~PT_CLOSEFIGURE)!=PT_BEZIERTO)fputc('C',out);}
 else return 0;
 fprintf(out,"%ld %ld%s",p[j].x,p[j].y,t[j]&PT_CLOSEFIGURE?"Z":" ");
 }
 fputs("\"/>",out);
 if(lo+min(drift,0)<0||hi+max(drift,0)>1600||top-rise<0||bot>560)return 0;
 frames++;
 compare_value(0,lo+min(drift,0),"left",1);
 compare_value(hi+max(drift,0),1600,"right",1);
 compare_value(0,top-rise,"top",1);
 compare_value(bot,560,"bottom",1);
 if(hot&&!peak)fprintf(out,"<animateTransform attributeName=\"transform\" type=\"translate\" calcMode=\"discrete\" dur=\"5s\" keyTimes=\"0;0.28;0.36;0.44;0.52;0.68;0.76;0.84;1\" values=\"0 0;%d %d;%d %d;%d %d;%d %d;%d %d;%d %d;0 0;0 0\" fill=\"freeze\"/>",drift/4,-rise/4,drift/2,-rise/2,3*drift/4,-3*rise/4,drift,-rise,drift/2,-rise/2,drift/4,-rise/4);
 if(peak)fputs("</g>",out);
 fputs("</g>\n",out);return 1;
}
int wmain(int argc,wchar_t **argv){
 if(argc>1&&!wcscmp(argv[1],L"--peak")){peak=1;argc--;argv++;}
 if(argc<5||argc>6){fputs("type213 \"I almost said it.\" almost new.svg new.lean [font]\n",stderr);return 2;}
 size_t len=wcslen(argv[1]),count=wcslen(argv[2]);wchar_t *hit=wcsstr(argv[1],argv[2]);
 if(!hit||!count||!len||len>60||wcsstr(hit+1,argv[2]))return 3;
 HDC dc=CreateCompatibleDC(NULL);
 const wchar_t *face=argc==6?argv[5]:L"Arial";
 HFONT font=CreateFontW(-112,0,0,0,700,0,0,0,DEFAULT_CHARSET,OUT_TT_ONLY_PRECIS,0,NONANTIALIASED_QUALITY,0,face);
 if(!dc||!font)return 4;
 HGDIOBJ old=SelectObject(dc,font);SetBkMode(dc,TRANSPARENT);SetTextAlign(dc,TA_BASELINE);
 wchar_t actual[128];if(!GetTextFaceW(dc,128,actual)||_wcsicmp(face,actual))return 5;
 int width=0,advance[60];
 for(size_t i=0;i<len;i++){
 wchar_t c=argv[1][i];WORD id;SIZE s;
 if(c<32||(c>=0xd800&&c<=0xdfff)||GetGlyphIndicesW(dc,&c,1,&id,GGI_MARK_NONEXISTING_GLYPHS)==GDI_ERROR||id==0xffff||!GetTextExtentPoint32W(dc,&c,1,&s)||s.cx<=0)return 6;
 width+=advance[i]=s.cx;
 }
 if(width>1400)return 7;
 char text[256];if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,argv[1],-1,text,sizeof text,NULL,NULL))return 8;
 out=_wfopen(argv[3],L"wx");cert=_wfopen(argv[4],L"wx");if(!out||!cert)return 9;
 proof=cert;cert_header();(void)cert_frame;
 fputs("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 1600 560\" role=\"img\"><title>",out);escaped(text);
 fputs("</title>",out);
 if(!peak)fputs("<style>@media (prefers-reduced-motion: reduce){g{transform:none!important}}</style>",out);
 fputs("<rect width=\"1600\" height=\"560\" rx=\"30\" fill=\"#181628\"/>\n",out);
 int x=(1600-width)/2;
 for(size_t i=0;i<len;i++){
 int j=(int)i-(int)(hit-argv[1]),hot=j>=0&&j<(int)count;
 int drift=hot?(2*j-(int)count+1)*8:0,rise=hot?48+((j*11)%13)*12:0;
 if(argv[1][i]!=' '&&!outline(dc,argv[1][i],x,drift,rise,hot))return 10;
 x+=advance[i];
 }
 fputs("</svg>",out);SelectObject(dc,old);DeleteObject(font);DeleteDC(dc);
 return fclose(out)||fclose(cert);
}



