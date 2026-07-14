//Implementing the goto in assembly


// 0 represents false
// -1 or anything else represents true


// goto LABEL
@LABEL
0;JMP


//Implementing the if-goto in assembly


@SP
AM=M-1 // SP--, A = SP
D=M // value of top of the stack


//@GEN_LABEL
//D;JEQ 


@LABEL
D;JNE // if dosen't eq to 0 means true then jump, else continue


//(GEN_LABEL)
