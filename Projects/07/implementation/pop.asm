// addr=segmentpointer+i, SP--, *addr=*SP

//Hack asm Implementation for pop function:






@i
D=A
@segmentpointer
D=M+D   // D = segmptr + i


@SP
AM=M-1 // SP--, A = SP
D=M+D // D = addr + val

A=D-M
M=D-A
