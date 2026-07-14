// Pseudo code: (eq)

// SP--
// D=*SP
// SP--
// *SP == D
// SP++

// SP--, 
@SP
AM=M-1
D=M
A=A-1
D=M-D

@SP
A=M

@EQ
D;JEQ

M=0
(EQ)
M=-1

