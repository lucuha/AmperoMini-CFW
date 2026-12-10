#ifndef AMPERO_FLEX_SWIPE_H
#define AMPERO_FLEX_SWIPE_H
#include <stdint.h>

/* Relative movement avoids jumping to a new value on contact. Horizontal
 * motion wins only after a dead zone; vertical motion cancels the gesture. */
typedef struct { int x,y; unsigned state; } FlexSwipe;
enum { FLEX_SWIPE_IDLE, FLEX_SWIPE_WAIT, FLEX_SWIPE_DRAG, FLEX_SWIPE_IGNORE };

static inline int flex_swipe_move(FlexSwipe *s,int x,int y)
{
    int dx=x-s->x,dy=y-s->y;
    if(s->state==FLEX_SWIPE_WAIT) {
        int ax=dx<0?-dx:dx, ay=dy<0?-dy:dy;
        if(ay>=12 && ay>ax) s->state=FLEX_SWIPE_IGNORE;
        else if(ax>=8 && ax>ay) s->state=FLEX_SWIPE_DRAG;
    }
    return s->state==FLEX_SWIPE_DRAG?dx:0;
}

static inline int32_t flex_swipe_value(unsigned start,unsigned lo,unsigned hi,
                                      unsigned width,int delta)
{
    if(hi<=lo || !width) return start;
    if(delta<-(int)width) delta=-(int)width;
    if(delta>(int)width) delta=width;
    return (int32_t)start + delta*(int32_t)(hi-lo)/(int32_t)width;
}
#endif
