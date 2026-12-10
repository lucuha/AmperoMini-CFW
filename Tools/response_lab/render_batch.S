.syntax unified
.thumb
.global render_batch
.thumb_func
render_batch:
 push {r4,r5,r6,lr}
 mov r4,r0
 mov r5,r1
 mov r6,r2
1:
 mov r0,r4
 movs r1,#128
 blx r6
 cmp r0,#1
 bne 2f
 add.w r4,r4,#512
 subs r5,#1
 bne 1b
2:
 pop {r4,r5,r6,pc}
