// *SP=i, SP++

// Hack asm Implementation for PUSH_CONSTANT_SEGM function:

@i
D=A

@SP
AM=M+1  // SP++, A = SP
A=A-1   // A--: to return back to that current SP
M=D //RAM[A--] = D = i

AM=M-1
