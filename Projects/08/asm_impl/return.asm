// endFrame and retAddr are temporary variables.
// The pointer notation *addr denotes RAM[addr].

// endFrame = LCL 			 gets the address at the frame’s end
// retAddr = *(endFrame – 5) 		 gets the return address
// *ARG = pop() 			 puts the return value for the caller

// SP = ARG + 1 		 repositions SP

// THAT = *(endFrame – 1) 		 restores THAT
// THIS = *(endFrame – 2) 		 restores THIS
// ARG = *(endFrame – 3) 		 restores ARG
// LCL = *(endFrame – 4) 		 restores LCL

// goto retAddr			jumps to the return adress


// endFrame = LCL 
@LCL
D=M
@endframe
M=D


// retAddr = *(endFrame – 5) 
@5
D=A
@endframe
A=M-D
D=M
@retaddr
M=D


// *ARG = pop() 
@SP
AM=M-1
D=M

@ARG
M=D

// SP = ARG + 1 
@ARG
D=M
@SP
M=D+1

// segp = *(endFrame – i) 
@i
D=A
@endframe
A=M-D
D=M
@segp
M=D

// goto retAddr	
@retAddr
A=M
0;JMP



