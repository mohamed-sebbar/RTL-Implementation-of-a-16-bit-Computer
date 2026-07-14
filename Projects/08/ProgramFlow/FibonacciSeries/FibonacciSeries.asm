// push argument 1
@1
D=A
@ARG
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// pop pointer 1           // that = argument[1]
@SP
AM=M-1
D=M
@THAT
M=D
// push constant 0
@0
D=A
@SP
AM=M+1
A=A-1
M=D
// pop that 0              // first element in the series = 0
@0
D=A
@THAT
D=M+D
@SP
AM=M-1
D=M+D
A=D-M
M=D-A
// push constant 1
@1
D=A
@SP
AM=M+1
A=A-1
M=D
// pop that 1              // second element in the series = 1
@1
D=A
@THAT
D=M+D
@SP
AM=M-1
D=M+D
A=D-M
M=D-A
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
// pop argument 0          // num_of_elements -= 2 (first 2 elements are set)
@0
D=A
@ARG
D=M+D
@SP
AM=M-1
D=M+D
A=D-M
M=D-A
// label MAIN_LOOP_START
(MAIN_LOOP_)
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
// if-goto COMPUTE_ELEMENT // if num_of_elements > 0, goto COMPUTE_ELEMENT
@SP
AM=M-1
D=M
@COMPUTE_EL
D;JNE
// goto END_PROGRAM        // otherwise, goto END_PROGRAM
@END_PROGRA
0;JMP
// label COMPUTE_ELEMENT
(COMPUTE_EL)
// push that 0
@0
D=A
@THAT
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// push that 1
@1
D=A
@THAT
A=M+D
D=M
@SP
AM=M+1
A=A-1
M=D
// add
@SP
AM=M-1
D=M
A=A-1
M=M+D
// pop that 2              // that[2] = that[0] + that[1]
@2
D=A
@THAT
D=M+D
@SP
AM=M-1
D=M+D
A=D-M
M=D-A
// push pointer 1
@THAT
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
// add
@SP
AM=M-1
D=M
A=A-1
M=M+D
// pop pointer 1           // that += 1
@SP
AM=M-1
D=M
@THAT
M=D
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
// pop argument 0          // num_of_elements--
@0
D=A
@ARG
D=M+D
@SP
AM=M-1
D=M+D
A=D-M
M=D-A
// goto MAIN_LOOP_START
@MAIN_LOOP_
0;JMP
// label END_PROGRAM
(END_PROGRA)

