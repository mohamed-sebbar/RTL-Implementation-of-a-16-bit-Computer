// call functionName nArgs

// push retAddrLabel    Generates and pushes this label

// push LCL             Saves the caller’s LCL
// push ARG             Saves the caller’s ARG
// push THIS            Saves the caller’s THIS
// push THAT            Saves the caller’s THAT

// ARG = SP – 5 – nArgs      Repositions ARG
// LCL = SP                  Repositions LCL

// goto functionName         Transfers control to the callee
// (retAddrLabel)           Injects this label into the code


//*SP = retaddr

// push retAddrLabel 
@retaddr
D=A

@SP
AM=M+1
A=A-1
M=D

// push LCL 
@SP
AM=M+1
A=A-1
M=0


// ARG = SP – 5 – nArgs 
@SP
D=M
@5
D=D-A
@nArgs
D=D-A

@ARG
M=D


// LCL = SP 
@SP
D=M
@LCL
M=D







