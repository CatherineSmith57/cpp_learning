#include <fstream> // Include the file stream library for file operations
using namespace std;

// Define a macro D that takes an expression 'a', prints its name and value to the output file, then evaluates the expression
#define D(a) T << #a << endl; a

// Create an ofstream object named T and open a file named "output.out" for writing
ofstream T("output.out");

int main()
{
    // Initialize an integer variable 'i' with the value 53 and print its initialization to the output file
    D(int i = 53;)
    
    // Initialize a float variable 'f' with the value 4700113.141593 and print its initialization to the output file
    D(float f = 4700113.141593;)
    
    // Declare a character pointer 's' pointing to the string "Is there any more?" (not printed or used yet)
    char *s = "Is there any more?";
    
    // Set the unit buffer flag on the output stream, which forces flushing after each insertion operation
    D(T.setf(ios::unitbuf);)
    
    // Set the show base flag on the output stream, which prefixes numbers with their base indicator (e.g., 0x for hex)
    D(T.setf(ios::showbase);)
    
    // Set the uppercase flag on the output stream, which converts letters in hexadecimal digits to uppercase
    D(T.setf(ios::uppercase);)
    
    // Set the show pos flag on the output stream, which prefixes positive numbers with a plus sign
    D(T.setf(ios::showpos);)
    
    // Print the integer 'i' to the output file
    D(T << i << endl;)
    
    // Set the base field of the output stream to hexadecimal
    D(T.setf(ios::hex, ios::basefield);)
    
    // Print the integer 'i' in hexadecimal format to the output file
    D(T << i << endl;)
    
    // Unset the uppercase flag on the output stream
    D(T.unsetf(ios::uppercase);)
    
    // Set the base field of the output stream to octal
    D(T.setf(ios::oct, ios::basefield);)
    
    // Print the integer 'i' in octal format to the output file
    D(T << i << endl;)
    
    // Unset the show base flag on the output stream
    D(T.unsetf(ios::showbase);)
    
    // Set the base field of the output stream back to decimal
    D(T.setf(ios::dec, ios::basefield);)
    
    // Set the adjust field of the output stream to left justification
    D(T.setf(ios::left, ios::adjustfield);)
    
    // Set the fill character of the output stream to '0'
    D(T.fill('0');)
    
    // Print the current fill character to the output file
    D(T << "fill char: " << T.fill() << endl;)
    
    // Set the width of the next output field to 8 characters
    D(T.width(8);)
    
    // Print the integer 'i' with a minimum width of 8 characters, padded with zeros if necessary
    T << i << endl;
    
    // Set the adjust field of the output stream to right justification
    D(T.setf(ios::right, ios::adjustfield);)
    
    // Set the width of the next output field to 8 characters
    D(T.width(8);)
    
    // Print the integer 'i' with a minimum width of 8 characters, right-justified and padded with spaces if necessary
    T << i << endl;
    
    // Set the adjust field of the output stream to internal justification
    D(T.setf(ios::internal, ios::adjustfield);)
    
    // Set the width of the next output field to 8 characters
    D(T.width(8);)
    
    // Print the integer 'i' with a minimum width of 8 characters, internally justified (sign is at the beginning, padding between sign and number)
    T << i << endl;
    
    // Print the integer 'i' without setting a specific width
    D(T << i << endl;)
    
    // Unset the show pos flag on the output stream
    D(T.unsetf(ios::showpos);)
    
    // Set the show point flag on the output stream, which ensures that floating-point numbers always have a decimal point
    D(T.setf(ios::showpoint);)
    
    // Print the current precision of the output stream to the output file
    D(T << "prec= " << T.precision() << endl;)
    
    // Set the float field of the output stream to scientific notation
    D(T.setf(ios::scientific, ios::floatfield);)
    
    // Print a newline and the float 'f' in scientific notation to the output file
    D(T << endl << f << endl;)
    
    // Set the float field of the output stream to fixed-point notation
    D(T.setf(ios::fixed, ios::floatfield);)
    
    // Print the float 'f' in fixed-point notation to the output file
    D(T << f << endl;)
    
    // Reset the float field of the output stream to default (no specific formatting)
    D(T.setf(0, ios::floatfield);)
    
    // Print the float 'f' in default notation to the output file
    D(T << f << endl;)
    
    // Set the precision of the output stream to 16 significant digits
    D(T.precision(16);)
    
    // Print the new precision of the output stream to the output file
    D(T << "prec= " << T.precision() << endl;)
    
    // Print a newline and the float 'f' with increased precision to the output file
    D(T << endl << f << endl;)
    
    // Set the float field of the output stream to scientific notation again
    D(T.setf(ios::scientific, ios::floatfield);)
    
    // Print a newline and the float 'f' in scientific notation with increased precision to the output file
    D(T << endl << f << endl;)
    
    // Set the float field of the output stream to fixed-point notation again
    D(T.setf(ios::fixed, ios::floatfield);)
    
    // Print the float 'f' in fixed-point notation with increased precision to the output file
    D(T << f << endl;)
    
    // Reset the float field of the output stream to default again
    D(T.setf(0, ios::floatfield);)
    
    // Print the float 'f' in default notation with increased precision to the output file
    D(T << f << endl;)
    
    // Set the width of the next output field to 8 characters
    D(T.width(8);)
    
    // Print the string 's' with a minimum width of 8 characters, left-justified and padded with spaces if necessary
    T << s << endl;
    
    // Set the width of the next output field to 36 characters
    D(T.width(36);)
    
    // Print the string 's' with a minimum width of 36 characters, right-justified and padded with spaces if necessary
    T << s << endl;
    
    // Set the adjust field of the output stream to left justification again
    D(T.setf(ios::left, ios::adjustfield);)
    
    // Set the width of the next output field to 36 characters
    D(T.width(36);)
    
    // Print the string 's' with a minimum width of 36 characters, left-justified and padded with spaces if necessary
    T << s << endl;
    
    // Unset the show point flag on the output stream
    D(T.unsetf(ios::showpoint);)
    
    // Unset the unit buffer flag on the output stream
    D(T.unsetf(ios::unitbuf);)
}
