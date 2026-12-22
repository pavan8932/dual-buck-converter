* Net-for-net copy of dual_buck.kicad_sch. Needs: V(in) source, param I1, I2 loads.
.include tps54202.lib
RF1 in n1 0.15
.model SS34 D(Is=2u N=1.05 Rs=0.04 Cjo=300p BV=40)
.model SMBJ15A D(Is=1n N=1.2 Rs=0.1 BV=17.6 IBV=1m Cjo=1n)
D1 n1 V12 SS34
D2 0 V12 SMBJ15A
C13 V12 0 100u Rser=0.3
C1 V12 0 7u Rser=5m
C2 V12 0 100n
C7 V12 0 7u Rser=5m
C8 V12 0 100n
R5 V12 EN 316k
R6 EN 0 45.3k
* CH1 5 V
XU1 0 SW1 V12 FB1 EN BOOT1 TPS54202
C3 BOOT1 SW1 100n
L1 SW1 V5 33u Rser=145m
C4 V5 0 17u Rser=5m
C5 V5 0 17u Rser=5m
C6 V5 FB1 75p
R1 V5 FB1 102k
R2 FB1 0 13.7k
* CH2 3.3 V
XU2 0 SW2 V12 FB2 EN BOOT2 TPS54202
C9 BOOT2 SW2 100n
L2 SW2 V33 33u Rser=145m
C10 V33 0 17u Rser=5m
C11 V33 0 17u Rser=5m
C12 V33 FB2 56p
R3 V33 FB2 100k
R4 FB2 0 22.1k
.options plotwinsize=0
.save V(in) V(V12) V(EN) V(V5) V(V33) V(SW1) V(SW2) V(FB1) V(FB2) V(XU1:on) I(V1) I(L1) I(L2)
