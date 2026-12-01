#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
// Goddard numbers: n deficient and D(n)=#deficient<=n is abundant.
int main(int argc,char**argv){
  uint64_t N=strtoull(argv[1],0,10);
  uint64_t S=1<<22;
  uint8_t *ab=calloc(N/8+2,1); // abundant bitset
  uint64_t *sg=malloc(S*8);
  uint64_t D=0; uint64_t run=0; int best=0;
  int maxrun=0; uint64_t tw=0;
  uint64_t sq=(uint64_t)sqrt((double)N)+2;
  for(uint64_t L=1;L<=N;L+=S){
    uint64_t R=L+S; if(R>N+1)R=N+1; uint64_t len=R-L;
    memset(sg,0,len*8);
    for(uint64_t d=1;d*d<R;d++){
      uint64_t start=d*d; if(start<L){ start=((L+d-1)/d)*d; }
      for(uint64_t m=start;m<R;m+=d){
        uint64_t q=m/d; // pair (d,q), q>=d
        if(q==d) sg[m-L]+=d; else sg[m-L]+=d+q;
      }
    }
    for(uint64_t n=L;n<R;n++){
      uint64_t s=sg[n-L];
      int defi = s<2*n; int abun = s>2*n;
      if(abun) ab[n>>3]|=1<<(n&7);
      int gold=0;
      if(defi){ D++; uint64_t dn=D; if(ab[dn>>3]>>(dn&7)&1) gold=1; }
      if(gold){ run++; if(run==2) tw++; if(run>=3 && run>=maxrun){ maxrun=run; printf("run %llu ending at n=%llu\n",(unsigned long long)run,(unsigned long long)n); fflush(stdout);} }
      else run=0;
    }
  }
  printf("maxrun %d twins %llu\n",maxrun,(unsigned long long)tw);
}
