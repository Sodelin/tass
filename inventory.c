// SPDX-License-Identifier: MIT
// Usage: inventory track.ass new.csv new.lean
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
static int readrow(FILE *f,char **s,size_t *cap){
 size_t n=0;
 for(;;){
 int c=getc(f);
 if(c==EOF&&!n)return 0;
 if(!c)exit(3);
 if(n==*cap){
 if(*cap>SIZE_MAX/2)exit(3);
 *cap=*cap?2*(*cap):4096;
 char *next=realloc(*s,*cap);if(!next)exit(3);*s=next;
 }
 if(c==EOF||c=='\n'){(*s)[n]=0;return 1;}
 (*s)[n++]=(char)c;
 }
}
static int ticks(char *s){
 int h,m,t,c,n=0;
 if(sscanf(s,"%1d:%2d:%2d.%2d%n",&h,&m,&t,&c,&n)!=4||s[n]||m<0||m>=60||t<0||t>=60||c<0||h<0)return -1;
 return ((h*60+m)*60+t)*100+c;
}
int main(int argc,char **argv){
 if(argc!=4)return 2;
 FILE*f=fopen(argv[1],"rb"),*o=fopen(argv[2],"wx"),*p=fopen(argv[3],"wx");
 if(!f||!o||!p)return 2;
 char *line=NULL;size_t capacity=0,row=0,n=0,total=0,surfaces=0,signs=0,other=0,mark=0,unequal=0,blocks=0;
 fprintf(o,"line,start_cs,end_cs,style,role,kf_count,kf_cs,remaining_cs,review\n");
 while(readrow(f,&line,&capacity)){
 row++;
 if(strncmp(line,"Dialogue: ",10))continue;
 char *v[10]={line+10};
 for(int i=1;i<=9;i++){char *q=strchr(v[i-1],',');if(!q)return 4;*q=0;v[i]=q+1;}
 int a=ticks(v[1]),b=ticks(v[2]),dur=b-a,sum=0,k=0;
 if(a<0||b<=a||!isalpha((unsigned char)*v[3]))return 5;
 for(char *q=v[9];(q=strstr(q,"\\kf"));q+=3){
 char *e;long x=strtol(q+3,&e,10);if(e==q+3||x<=0||x>3600000||sum>3600000-x)return 6;
 sum+=(int)x;k++;}
 const char*role="other",*review="unclassified";total++;
 if(k){
 n++;blocks+=k;role="karaoke";review="audio_unverified";unequal+=sum!=dur;
 fprintf(p,"theorem cue%zu : (%d : Nat) = %d := Eq.refl _\n#print cue%zu\n#print axioms cue%zu\n",row,sum,dur,row,row);
 }else if(strstr(v[9],"\xE2\x99\xAA")){role="music_marker";review="check_for_song";mark++;}
 else if(!strcmp(v[3],"Surface")){role="surface";review="mask_unverified";surfaces++;}
 else{
 const char *styles[]={"Rail","Shirts","Apology","Bubble","Message","Banner","Projection",NULL};
 for(int i=0;styles[i];i++)if(!strcmp(styles[i],v[3]))role="sign_candidate";
 if(strstr(v[9],"\\pos(")||strstr(v[9],"\\move(")||strstr(v[9],"\\p1"))role="sign_candidate";
 if(!strcmp(role,"sign_candidate")){signs++;review="source_unverified";}else other++;
 }
 fprintf(o,"%zu,%d,%d,%s,%s,%d,%d,%d,%s\n",row,a,b,v[3],role,k,sum,dur-sum,review);
 }
 free(line);
 if(ferror(f)||ferror(o)||ferror(p)||fclose(o)||fclose(p)||!total)return 7;
 fprintf(stderr,"events %zu karaoke %zu segments %zu unequal %zu note_only %zu surface %zu sign_candidates %zu other %zu\n",total,n,blocks,unequal,mark,surfaces,signs,other);
 return unequal?1:0;
}
