// if pop pointer 0 then access this
//                   else access that.


//SP--
@SP
M=M-1


// The core logic:
@SP
A=M
D=M


	
// Suppose we have "pop pointer 0"
// then:
// SP--, THIS = *SP
@THIS
A=D

// else we have "pop pointer 1"
// then:
// SP--, THAT = *SP
@THAT
A=D

