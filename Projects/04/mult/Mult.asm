// This file is part of www.nand2tetris.org
// and the book "The Elements of Computing Systems"
// by Nisan and Schocken, MIT Press.
// File name: projects/04/Mult.asm

// Multiplies R0 and R1 and stores the result in R2.
// (R0, R1, R2 refer to RAM[0], RAM[1], and RAM[2], respectively.)
//
// This program only needs to handle arguments that satisfy
// R0 >= 0, R1 >= 0, and R0*R1 < 32768.

// Put your code here.

// if R0=0 jump to zero
@R0
D=M
@ZERO
D; JEQ

// if R1=0 jump to zero
@R1 
D=M
@ZERO
D; JEQ

// setting i to 1
@i
M=1

// setting R2 to 0
@R2
M=0

// Entering the loop
(LOOP)
@i
D=M
@R0
D=D-M // D = i - R0
@END
D;JGT // if D=0 End

@R1 
D=M

@R2
M=M+D // R2 = R2 + R1 (R0 times: line 39)

@i 
M=M+1 // i++

@LOOP
0;JMP

// The zero result
(ZERO)
@R2
M=0

// End of the program
(END)
@END
0;JMP

