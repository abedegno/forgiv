; F2806x_DBGIER.asm: TI's setDBGIER, unchanged: write the debug interrupt enable register from AL.
; Nothing in this image calls it.
; Entry point: setDBGIER. Data: none.

        .global _setDBGIER
        .text

_setDBGIER:
        MOV     *SP++, AL
        POP     DBGIER
        LRETR

        .end
