// Pseudo code:(or)

//  SP--
//  D = *SP
//  SP-- 
//  *SP = *SP | D
//  SP++


// SP--, D = *SP
@SP
AM=M-1
D=M
A=A-1
M=M|D

// Pseudo code:(and)

//  SP--
//  D = *SP
//  SP-- 
//  *SP = *SP & D
//  SP++


// SP--, D = *SP
@SP
AM=M-1
D=M
A=A-1
M=M&D
