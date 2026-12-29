#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
/* Second implementation: SPF sieve, divisors by enumeration d|n,
   r by O(tau^2) definition. Usage: verify2 N (prints aggregates JSON) */
int main(int argc,char**argv){
  uint32_t N=argc>1?(uint32_t)strtoul(argv[1],0,10):10000000u;
  uint32_t *spf=malloc((N+1)*sizeof(uint32_t));
  for(uint32_t i=2;i<=N;i++) if(!spf[i]){ spf[i]=i;
    if((uint64_t)i*i<=N) for(uint64_t j=(uint64_t)i;j<=N;j+=i) if(!spf[j]) spf[j]=i; }
  spf[1]=1;
  uint32_t divs[4096];
  unsigned long long sumr=0,sumt=0,sumtp=0,rzero=0,exceed[21]={0},first[21]={0};
  unsigned long long maxr=0,maxrn=0;
  for(uint32_t n=1;n<=N;n++){
    /* factor via spf, generate divisors */
    uint32_t x=n,nd=1; divs[0]=1;
    while(x>1){ uint32_t p=spf[x]; int e=0; while(x%p==0){x/=p;e++;}
      uint32_t cur=nd,pw=1;
      for(int i=1;i<=e;i++){ pw*=p; for(uint32_t t=0;t<cur;t++) divs[nd++]=divs[t]*pw; } }
    unsigned long long r=0;
    for(uint32_t a=0;a<nd;a++) for(uint32_t b=0;b<nd;b++)
      if(divs[a]<divs[b] && divs[b]<2u*divs[a]) r++;
    uint32_t seen=0,tp=0;
    for(uint32_t a=0;a<nd;a++){ int k=31-__builtin_clz(divs[a]);
      if(!(seen>>k&1)){ seen|=1u<<k; tp++; } }
    sumr+=r; sumt+=nd; sumtp+=tp; if(!r) rzero++;
    for(int k=0;k<21;k++) if(r>(unsigned long long)k*nd){ exceed[k]++; if(!first[k]) first[k]=n; }
    if(r>maxr){ maxr=r; maxrn=n; }
  }
  printf("{\"N\":%u,\"sum_r\":%llu,\"sum_tau\":%llu,\"sum_tau_plus\":%llu,\"r_zero\":%llu,\"max_r\":%llu,\"max_r_n\":%llu,\"exceed\":[",
    N,sumr,sumt,sumtp,rzero,maxr,maxrn);
  for(int k=0;k<21;k++) printf("%s%llu",k?",":"",exceed[k]);
  printf("],\"first\":[");
  for(int k=0;k<21;k++) printf("%s%llu",k?",":"",first[k]);
  printf("]}\n");
  return 0;
}
