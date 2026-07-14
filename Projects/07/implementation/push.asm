// addr=segmentpointer+i, *SP=*addr, SP++

// Hack asm Implementation for PUSH function:

// addr=LCL+i :

@i
D=A
@segmentpointer
A=M+D   // D = segmptr + i

D=M // D = RAM[addr]

@SP
AM=M+1 // SP++, A = SP
A=A-1   // A--: to return back to that current SP
M=D // RAM[A--] = D = RAM[addr]



