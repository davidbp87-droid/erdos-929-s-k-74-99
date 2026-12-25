#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int primes[32], np, Mtarget;
static unsigned __int128 masks[32][64];
static uint64_t nodes;
static int witness[32];
static unsigned __int128 FULL;
static int dfs(unsigned __int128 covered, int used_mask){
 nodes++;
 if(covered==FULL) return 1;
 unsigned __int128 unc=~covered & FULL;
 int q=__builtin_ctzll((unsigned long long)unc);
 if(q==0 && unc>>64) q=64+__builtin_ctzll((unsigned long long)(unc>>64));
 for(int i=0;i<np;i++){
  if(used_mask>>i&1) continue;
  int p=primes[i]; int s=q%p; if(s==0) continue;
  if(dfs(covered|masks[i][s],used_mask|(1<<i))){witness[i]=s;return 1;}
 }
 return 0;
}
int main(int argc,char**argv){
 int pr=atoi(argv[1]); Mtarget=atoi(argv[2]);
 int all[]={3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};
 np=0; for(int i=0;all[i]<=pr;i++)primes[np++]=all[i];
 FULL=((unsigned __int128)1<<(Mtarget+1))-1;
 for(int i=0;i<np;i++)for(int s=1;s<primes[i];s++){
   unsigned __int128 m=0;
   for(int pos=s;pos<=Mtarget;pos+=primes[i])m|=(unsigned __int128)1<<pos;
   masks[i][s]=m;}
 memset(witness,-1,sizeof witness);
 int sat=dfs(1,0);
 printf("p_r=%d m=%d sat=%d nodes=%llu\n",pr,Mtarget,sat,(unsigned long long)nodes);
 if(sat){for(int i=0;i<np;i++)printf("%d:%d ",primes[i],witness[i]);printf("\n");}
 return 0;
}
