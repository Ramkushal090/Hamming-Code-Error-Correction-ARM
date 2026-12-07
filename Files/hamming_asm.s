
        AREA    HammingAsm, CODE, READONLY
        THUMB

        EXPORT  hamming_parity_asm
        EXPORT  hamming_syndrome_asm


; Function 1: Calculate P1, P2 and P4
; Input: R0, where R0 is the starting address 7-bit code array
; Output: P1 is bit 0, P2 is bit 1, P4 is bit 2
; R0 = Packed parity bits


hamming_parity_asm PROC
	
	    PUSH    {R4, R5}
		
		; according to ARM Procedure Call Standard the first argument of the fucntion call is R0
        ; P1 = code[2] XOR code[4] XOR code[6]
        LDRB    R1, [R0, #2]
        LDRB    R2, [R0, #4]
        LDRB    R3, [R0, #6]

        EOR     R1, R1, R2
        EOR     R1, R1, R3

        ; P2 = code[2] XOR code[5] XOR code[6]
        LDRB    R2, [R0, #2]
        LDRB    R3, [R0, #5]
        LDRB    R12, [R0, #6]

        EOR     R2, R2, R3
        EOR     R2, R2, R12

        ; P4 = code[4] XOR code[5] XOR code[6]
        LDRB    R3, [R0, #4]
        LDRB    R12, [R0, #5]
        LDRB    R4, [R0, #6]

        EOR     R3, R3, R12
        EOR     R3, R3, R4

        ; Pack P1, P2 and P4 into R0
        MOV     R0, R1
		
		; Left shift R2 OR R3 and do bit wise OR with the new R0
		; so finally R0 contains smth like this: R3,R2,R1
		; so the array "parity" in C receives this and then we place the bits correctly in the array "code"
        ORR     R0, R0, R2, LSL #1
        ORR     R0, R0, R3, LSL #2
		
		; outputs 3 parity bits as P4,P2,P1

        POP     {R4, R5}
        BX      LR

        ENDP


; Function 2: Calculates the syndrome, receives a 7 bit received input and outputs a 3 bit "syndrome_out" array

hamming_syndrome_asm PROC
	
	    PUSH    {R4, R5}

        ; S1 = b1 XOR b3 XOR b5 XOR b7
        LDRB    R1, [R0, #0]
        LDRB    R2, [R0, #2]
        LDRB    R3, [R0, #4]
        LDRB    R12, [R0, #6]

        EOR     R1, R1, R2
        EOR     R1, R1, R3
        EOR     R1, R1, R12

        ; S2 = b2 XOR b3 XOR b6 XOR b7
        LDRB    R2, [R0, #1]
        LDRB    R3, [R0, #2]
        LDRB    R12, [R0, #5]
        LDRB    R4, [R0, #6]

        EOR     R2, R2, R3
        EOR     R2, R2, R12
        EOR     R2, R2, R4

        ; S4 = b4 XOR b5 XOR b6 XOR b7
        LDRB    R3, [R0, #3]
        LDRB    R12, [R0, #4]
        LDRB    R4, [R0, #5]
        LDRB    R5, [R0, #6]

        EOR     R3, R3, R12
        EOR     R3, R3, R4
        EOR     R3, R3, R5

        ; Pack syndrome into R0
        MOV     R0, R1
		
		; Left shift R2 OR R3 and do bit wise OR with the new R0
		; so finally R0 contains smth like this: R3,R2,R1
		; so the array "syndrome_out" in C receives this and then we use this to flip the bit in received 7 bits
        ORR     R0, R0, R2, LSL #1
        ORR     R0, R0, R3, LSL #2
		
		; outputs 3 syndrome bits as S4,S2,S1

        POP     {R4, R5}
        BX      LR

        ENDP

        END
