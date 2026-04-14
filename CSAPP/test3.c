/* Declaration of data type where 4 bytes are packed into an unsigned */

typedef unsigned packed_t;
/* Extract byte from word. Return as signed integer */

int xbyte(packed_t word, int bytenum);
//也就是说，函数会从 32 位 unsigned 中抽取出指定的字节，再把它符号扩展为一个 32 位 int。
//给出函数的正确实现，只能使用左右移位、最多一个减法和强制类型转换。
//可选规则禁止运算符: =

int xbyte(packed_t word, int bytenum) {

    
    // return (int)((int)(word << (unsigned)((sizeof(word) << 2) - (bytenum << 3))) >> (bytenum << 3)) >> (1 << 3);
    return (int)(word << ((3 << 3) - (bytenum << 3))) >> (3 << 3);
}

