// SPDX-License-Identifier: MIT
// Write deterministic regression inputs in a fresh directory.
#include <stdio.h>
#include <stdlib.h>
static FILE *fresh(const char *s){
 FILE*f=fopen(s,"wx");if(!f){perror(s);exit(1);}return f;
}
static void done(FILE*f){if(ferror(f)||fclose(f))exit(1);}
int main(void){
 FILE*f=fresh("line.txt");
 for(int i=0;i<80;i++)fputs("ABCD ",f);
 fputs("anchor",f);done(f);
 f=fresh("large.svg");
 fputs("<path d=\"M0 0 ",f);
 for(int i=0;i<220000;i++)fputs("L0 0 ",f);
 fputs("L1000000000000000000000000000000 0 L1000000000000000000000000000000 1000000000000000000000000000000 L0 1000000000000000000000000000000Z\"/>",f);
 done(f);
 f=fresh("large.expected.lean");
 fputs("theorem equalArea : Nat.mul 20 1",f);
 for(int i=0;i<60;i++)fputc('0',f);
 fputs(" = Nat.mul 2",f);for(int i=0;i<61;i++)fputc('0',f);
 fputs(" 1 := Eq.refl _\n#print equalArea\n#print axioms equalArea\n",f);done(f);
 f=fresh("big.ass");
 fputs("Dialogue: 0,0:00:00.00,0:00:01.00,Test,,0,0,0,,{\\kf100}",f);
 for(int i=0;i<65536;i++)fputc('x',f);
 fputc('\n',f);done(f);
 f=fresh("unit.svg");fputs("<path d=\"M0 0 L1 0 L1 1 L0 1 Z\"/>",f);done(f);
 f=fresh("broken.svg");fputs("<path d=\"M0 0 L1 0 L1 1 L0 1 Z\"/><path d=\"M1 2 C3",f);done(f);
 f=fresh("cube.svg");fputs("<path d=\"M0 0 C0 1 1 1 1 0Z\"/>",f);done(f);
 return 0;
}
