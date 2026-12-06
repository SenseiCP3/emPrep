; Initial stack (bottom -> top):
; [accumulator, counter]

PUSH 0       ; accumulator = 0
PUSH 3       ; counter = 3

loop:
    ; Stack: [accumulator, counter]

    SWAP     ; Stack: [counter, accumulator]
             ; Bring accumulator to the top so we can update it.

    PUSH 10  ; Stack: [counter, accumulator, 10]
    ADD      ; Stack: [counter, accumulator + 10]
             ; Pop 10 and accumulator, push their sum.

    SWAP     ; Stack: [accumulator + 10, counter]
             ; Bring counter to the top so we can decrement it.

    PUSH 1   ; Stack: [accumulator + 10, counter, 1]
    SUB      ; Stack: [accumulator + 10, counter - 1]
             ; Pop 1 and counter, push counter - 1.

    DUP      ; Stack: [accumulator + 10, counter - 1, counter - 1]
             ; Preserve the counter while checking whether it is zero.

    JZ done  ; Pops the duplicate condition.
             ; If zero, jump to done.
             ; Otherwise, continue with the original counter.

    JMP loop ; Repeat.

done:
    POP      ; Remove the counter (now zero).
    PRINT    ; Pop and print the accumulator.
    HALT