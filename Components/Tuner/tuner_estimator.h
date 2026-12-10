#ifndef AMPERO_TUNER_ESTIMATOR_H
#define AMPERO_TUNER_ESTIMATOR_H
#include <stdint.h>

enum { TUNER_EDGE_HISTORY=32, TUNER_EDGE_GROUPS=5, TUNER_EDGE_MAX_GROUP=4 };

/* Edges are newest first. A real period can span several unequal pulses
 * if a harmonic makes the comparator cross more than once per cycle.
 * Use the shortest group size with repeated, agreeing cycle lengths. */
static inline float tuner_period(const uint32_t *edges,unsigned count,uint32_t clock_hz)
{
    if (!clock_hz) return 0;
    uint32_t shortest=clock_hz/1500u, longest=clock_hz/27u;
    for(unsigned width=1;width<=TUNER_EDGE_MAX_GROUP;++width) {
        unsigned n=count/width;
        if(n>TUNER_EDGE_GROUPS) n=TUNER_EDGE_GROUPS;
        if(n<3) break;
        uint32_t sorted[TUNER_EDGE_GROUPS], recent=0;
        for(unsigned g=0;g<n;++g) {
            uint32_t sum=0;
            for(unsigned k=0;k<width;++k) {
                uint32_t edge=edges[g*width+k];
                if(!edge || edge>longest || sum>longest-edge) {sum=0;break;}
                sum+=edge;
            }
            if(!g) recent=sum;
            unsigned i=g;
            while(i && sorted[i-1]>sum) {sorted[i]=sorted[i-1];--i;}
            sorted[i]=sum;
        }
        uint32_t median=sorted[n/2];
        if(median<shortest || median>longest || !recent) continue;
        uint32_t tolerance=median/80u+1u;
        uint32_t delta=recent>median?recent-median:median-recent;
        if(delta>tolerance) continue;
        uint32_t total=0;
        unsigned matches=0;
        for(unsigned i=0;i<n;++i) {
            delta=sorted[i]>median?sorted[i]-median:median-sorted[i];
            if(delta<=tolerance) {total+=sorted[i];++matches;}
        }
        if(matches>=3 && matches+1>=n) return (float)total/(float)matches;
    }
    return 0;
}
#endif
