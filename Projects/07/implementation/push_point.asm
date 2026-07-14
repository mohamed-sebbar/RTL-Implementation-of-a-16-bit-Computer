// if push pointer 0 then access this
//                   else access that.


// Suppose we have "push pointer 0"
// then:
// *SP = THIS, SP++
@THIS
D=A

// else we have "push pointer 1"
// then:
// *SP = THAT, SP++
@THAT
D=A



// The core logic:
@SP
AM=M+1
A=A-1
M=D
