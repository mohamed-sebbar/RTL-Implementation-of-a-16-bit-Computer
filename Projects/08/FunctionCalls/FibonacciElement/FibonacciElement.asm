// bootstrap
@256
D=A
@SP
M=D





// call Sys.init 0
@RETURNbootstrap
D=A
@SP
A=M
M=D // push return-address
@SP
M=M+1
@LCL
D=M
@SP
A=M
M=D // push LCL
@SP
M=M+1
@ARG
D=M
@SP
A=M
M=D // push ARG
@SP
M=M+1
@THIS
D=M
@SP
A=M
M=D // push THIS
@SP
M=M+1
@THAT
D=M
@SP
A=M
M=D // push THAT
@SP
M=M+1
D=M
@0
D=D-A
@5
D=D-A
@ARG
M=D // ARG = SP-n-5
@SP
D=M
@LCL
M=D // LCL = SP
@Sys.init
0;JMP // goto Sys.init
(RETURNbootstrap)






// function Sys.init 0
(Sys.init)
// push constant 4
@4
D=A
@SP
AM=M+1
A=A-1
M=D
// call Main.fibonacci 1   
@Sys.Main.fibon$ret.0
D=A
@SP
AM=M+1
A=A-1
M=D
@LCL
D=M
@SP
AM=M+1
A=A-1
M=D
@ARG
D=M
@SP
AM=M+1
A=A-1
M=D
@THIS
D=M
@SP
AM=M+1
A=A-1
M=D
@THAT
D=M
@SP
AM=M+1
A=A-1
M=D
@SP
D=M
@5
D=D-A
@1
D=D-A
@ARG
M=D
@SP
D=M
@LCL
M=D
@Main.fibon
0;JMP
(Sys.Main.fibon$ret.0)
// label WHILE
(WHILE)
// goto WHILE              
@WHILE
0;JMP
// function Main.fibonacci 0
(Main.fibon)
// push argument 0
@0
D=A
@ARG
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// push constant 2
@2
D=A
@SP
AM=M+1
A=A-1
M=D
// lt                    
@SP
AM=M-1
D=M
@SP
A=M-1
D=M-D
@LT0
D;JLT
@SP
A=M-1
M=0
@END0
0;JMP
(LT0)
@SP
A=M-1
M=-1
(END0)
// if-goto IF_TRUE
@SP
AM=M-1
D=M
@IF_TRUE
D;JNE
// goto IF_FALSE
@IF_FALSE
0;JMP
// label IF_TRUE          
(IF_TRUE)
// push argument 0        
@0
D=A
@ARG
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// return
@LCL
D=M
@endframe
M=D
@5
D=D-A
A=D
D=M
@retaddr
M=D
@SP
AM=M-1
D=M
@ARG
A=M
M=D
@ARG
D=M
@SP
M=D+1
@1
D=A
@endframe
A=M-D
D=M
@THAT
M=D
@2
D=A
@endframe
A=M-D
D=M
@THIS
M=D
@3
D=A
@endframe
A=M-D
D=M
@ARG
M=D
@4
D=A
@endframe
A=M-D
D=M
@LCL
M=D
@retaddr
A=M
0;JMP
// label IF_FALSE         
(IF_FALSE)
// push argument 0
@0
D=A
@ARG
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// push constant 2
@2
D=A
@SP
AM=M+1
A=A-1
M=D
// sub
@SP
AM=M-1
D=M
A=A-1
M=M-D
// call Main.fibonacci 1  
@Main.Main.fibon$ret.1
D=A
@SP
AM=M+1
A=A-1
M=D
@LCL
D=M
@SP
AM=M+1
A=A-1
M=D
@ARG
D=M
@SP
AM=M+1
A=A-1
M=D
@THIS
D=M
@SP
AM=M+1
A=A-1
M=D
@THAT
D=M
@SP
AM=M+1
A=A-1
M=D
@SP
D=M
@5
D=D-A
@1
D=D-A
@ARG
M=D
@SP
D=M
@LCL
M=D
@Main.fibon
0;JMP
(Main.Main.fibon$ret.1)
// push argument 0
@0
D=A
@ARG
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// push constant 1
@1
D=A
@SP
AM=M+1
A=A-1
M=D
// sub
@SP
AM=M-1
D=M
A=A-1
M=M-D
// call Main.fibonacci 1  
@Main.Main.fibon$ret.2
D=A
@SP
AM=M+1
A=A-1
M=D
@LCL
D=M
@SP
AM=M+1
A=A-1
M=D
@ARG
D=M
@SP
AM=M+1
A=A-1
M=D
@THIS
D=M
@SP
AM=M+1
A=A-1
M=D
@THAT
D=M
@SP
AM=M+1
A=A-1
M=D
@SP
D=M
@5
D=D-A
@1
D=D-A
@ARG
M=D
@SP
D=M
@LCL
M=D
@Main.fibon
0;JMP
(Main.Main.fibon$ret.2)
// add                    
@SP
AM=M-1
D=M
A=A-1
M=M+D
// return
@LCL
D=M
@endframe
M=D
@5
D=D-A
A=D
D=M
@retaddr
M=D
@SP
AM=M-1
D=M
@ARG
A=M
M=D
@ARG
D=M
@SP
M=D+1
@1
D=A
@endframe
A=M-D
D=M
@THAT
M=D
@2
D=A
@endframe
A=M-D
D=M
@THIS
M=D
@3
D=A
@endframe
A=M-D
D=M
@ARG
M=D
@4
D=A
@endframe
A=M-D
D=M
@LCL
M=D
@retaddr
A=M
0;JMP

