#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
/* Erdős #449 census: r(n)=#{(d1,d2): d1|n,d2|n,d1<d2<2 d1},
   tau(n)=#divisors, tau+(n)=#dyadic intervals [2^k,2^(k+1)) containing
   a divisor. Segmented factorisation, checkpoint JSON per block end
   listed on stdout; usage: census N BLOCK */
static uint32_t primes[10000]; static int nprimes;
static void sieve_primes(uint32_t lim){
  char *comp=calloc(lim+1,1);
  for(uint32_t i=2;i<=lim;i++) if(!comp[i]){ primes[nprimes++]=i;
    if((uint64_t)i*i<=lim) for(uint32_t j=i*i;j<=lim;j+=i) comp[j]=1; }
  free(comp);
}
typedef struct { uint32_t p[9]; uint8_t e[9]; uint8_t k; } Fac;
int main(int argc,char**argv){
  uint32_t N=argc>1?(uint32_t)strtoul(argv[1],0,10):1000000000u;
  uint32_t B=argc>2?(uint32_t)strtoul(argv[2],0,10):5000000u;
  sieve_primes(40000);
  uint32_t *rem=malloc((size_t)B*sizeof(uint32_t));
  Fac *fac=malloc((size_t)B*sizeof(Fac));
  uint32_t *divs=malloc(4096*sizeof(uint32_t));
  unsigned long long sumr=0,sumt=0,sumtp=0,rzero=0,exceed[21]={0};
  unsigned long long first[21]; for(int k=0;k<21;k++) first[k]=0;
  unsigned long long maxr=0,maxrn=0,maxtau=0;
  double maxratio=0; unsigned long long maxration=0,maxratior=0,maxratiot=1;
  unsigned long long ineq_fail=0;
  for(uint32_t lo=1; lo<=N; ){
    uint32_t hi=lo+B-1; if(hi>N||hi<lo) hi=N;
    uint32_t m=hi-lo+1;
    for(uint32_t i=0;i<m;i++){ rem[i]=lo+i; fac[i].k=0; }
    for(int pi=0;pi<nprimes;pi++){
      uint32_t p=primes[pi]; if((uint64_t)p*p>hi && p>hi) break;
      uint32_t start=(lo+p-1)/p*p;
      for(uint32_t x=start;x<=hi;x+=p){
        uint32_t i=x-lo; if(rem[i]%p) continue;
        uint8_t e=0; while(rem[i]%p==0){ rem[i]/=p; e++; }
        fac[i].p[fac[i].k]=p; fac[i].e[fac[i].k]=e; fac[i].k++;
      }
    }
    for(uint32_t i=0;i<m;i++){
      uint32_t n=lo+i;
      if(rem[i]>1){ fac[i].p[fac[i].k]=rem[i]; fac[i].e[fac[i].k]=1; fac[i].k++; }
      /* generate divisors */
      uint32_t nd=1; divs[0]=1;
      for(int j=0;j<fac[i].k;j++){
        uint32_t cur=nd; uint32_t pw=1;
        for(int e=1;e<=fac[i].e[j];e++){ pw*=fac[i].p[j];
          for(uint32_t t=0;t<cur;t++) divs[nd++]=divs[t]*pw; }
      }
      /* insertion sort */
      for(uint32_t a=1;a<nd;a++){ uint32_t v=divs[a]; uint32_t b=a;
        while(b>0&&divs[b-1]>v){ divs[b]=divs[b-1]; b--; } divs[b]=v; }
      unsigned long long r=0; uint32_t ptr=0;
      for(uint32_t a=0;a<nd;a++){
        if(ptr<a+1) ptr=a+1;
        while(ptr<nd && divs[ptr]<2u*divs[a]) ptr++;
        r += (ptr>a+1)?(ptr-a-1):0;
      }
      uint32_t tp=0; int last=-1;
      for(uint32_t a=0;a<nd;a++){ int k=31-__builtin_clz(divs[a]);
        if(k!=last){ tp++; last=k; } }
      sumr+=r; sumt+=nd; sumtp+=tp; if(r==0) rzero++;
      for(int k=0;k<21;k++) if(r>(unsigned long long)k*nd){
        exceed[k]++; if(!first[k]) first[k]=n; }
      if(r>maxr){ maxr=r; maxrn=n; }
      if(nd>maxtau) maxtau=nd;
      double ratio=(double)r/(double)nd;
      if(ratio>maxratio){ maxratio=ratio; maxration=n; maxratior=r; maxratiot=nd; }
      if((2*r+nd)*(unsigned long long)tp < (unsigned long long)nd*nd) ineq_fail++;
    }
    printf("{\"N\":%u,\"sum_r\":%llu,\"sum_tau\":%llu,\"sum_tau_plus\":%llu,"
      "\"r_zero\":%llu,\"max_r\":%llu,\"max_r_n\":%llu,\"max_tau\":%llu,"
      "\"max_ratio_n\":%llu,\"max_ratio_r\":%llu,\"max_ratio_tau\":%llu,"
      "\"ineq_fail\":%llu,\"exceed\":[",hi,sumr,sumt,sumtp,rzero,maxr,maxrn,
      maxtau,maxration,maxratior,maxratiot,ineq_fail);
    for(int k=0;k<21;k++) printf("%s%llu",k?",":"",exceed[k]);
    printf("],\"first\":[");
    for(int k=0;k<21;k++) printf("%s%llu",k?",":"",first[k]);
    printf("]}\n"); fflush(stdout);
    if(hi==N) break;
    lo=hi+1;
  }
  return 0;
}
