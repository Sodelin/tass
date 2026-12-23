// SPDX-License-Identifier: MIT
// Finite order checks on products supplied by the C front end.
static void cert_header(void){
    fputs("inductive D where\n  | d0 | d1 | d2 | d3 | d4 | d5 | d6 | d7 | d8 | d9\nstructure V where\n",proof);
    for(int i=0;i<16;i++)fprintf(proof,"  p%d : D\n",i);
    fputs("def cmp (a b : D) (tie : Bool) : Bool := D.casesOn (motive := fun _ => Bool) a\n",proof);
    for(int i=0;i<10;i++){
        fputs("  (D.casesOn (motive := fun _ => Bool) b",proof);
        for(int j=0;j<10;j++)fputs(i<j?" true":i==j?" tie":" false",proof);
        fputs(")\n",proof);
    }
    fputs("def ordered (a b : V) (allowEq : Bool) : Bool := ",proof);
    for(int i=0;i<16;i++)fprintf(proof,"(cmp a.p%d b.p%d ",i,i);
    fputs("allowEq))))))))))))))))\n#print D.casesOn\n#print cmp\n#print ordered\n#print axioms ordered\n",proof);
}
static void value(long long n){
    char buf[24];if(snprintf(buf,sizeof buf,"%016lld",n)!=16||n<0)fail("certificate overflow");
    fputs("⟨",proof);
    for(int i=0;i<16;i++)fprintf(proof,".d%c%s",buf[i],i==15?"⟩":",");
}
static void compare_value(long long a,long long b,const char *label,int inclusive){
    fprintf(proof,"theorem f%d_%s : ordered ",frames,label);
    value(a+100*hz);fputc(' ',proof);value(b+100*hz);
    fprintf(proof," %s = true := Eq.refl _\n#print f%d_%s\n#print axioms f%d_%s\n",
            inclusive?"true":"false",frames,label,frames,label);
}
static void cert_frame(long long u,long long t,long long v,long long a,long long b){
    fprintf(proof,"-- ticks %lld %lld %lld / %lld ; centiseconds %lld %lld\n",u,t,v,hz,a,b);
    compare_value(100*u,hz*a,"pastPrevious",0);
    compare_value(hz*a,100*t,"shown",1);
    compare_value(100*t,hz*b,"stillShown",0);
    compare_value(hz*b,100*v,"gone",1);
    if(exact){
        compare_value(100*t,hz*a,"startExact",1);
        compare_value(100*v,hz*b,"endExact",1);
    }
}
