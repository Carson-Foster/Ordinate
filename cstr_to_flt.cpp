#include <iostream>
#include <math.h>

// Function to convert an array of chars depicting a real number into a float that stores that number
// We assume we are given a char array of the desired real number and an unsigned char holding the 
// number of elements in the array. 

char test_num[] = "452.78"; // An arbitrary test number
unsigned char expr_len = 6;

float cstr_to_flt(char* num, unsigned char num_len) {

// First we need to find where the decimal (if there is one) is in the array.
// The default is that we assume the decimal is to the right of the last
// number:

unsigned char decimal_index = num_len;

// We also need to know the highest order (10^3, 10^6, 10^1 etc.) and 
// the lowest order (10^0, 10^-4, etc.). This can be found by knowing
// where the decimal is located in the array. With the default case
// of decimal_index = num_len:

float highest_order_exponent = num_len - 1;

// For example if we had '7000', num_len = 4  which gives
// highest_order_exponent = 4 - 1 = 3, which is correct. 

// The lowest order exponent is given by the formula:
// lowest_order_exponent = -(num_len - 1) + decimal_index.
// In the default case this is 0:

char lowest_order_exponent = 0;

// We then need to iterate through the array to find if there
// is a decimal present, and if there is, modify the 3 char 
// variables introduced above to the proper values:

for(int i = 0; i < num_len; i++) {

  if(num[i] == '.') {

    // Once the decimal has been found, perform the 
    // corrections and break out of the loop:

    decimal_index = i;

    highest_order_exponent = decimal_index - 1;
    //lowest_order_exponent =  -(num_len - 1) + decimal_index;

    break;
  
  }
}
// This is the float we will return:
float return_flt = 0.0;

// At this point we need to iterate through the expression again:

float ctr = 0;
float interim_flt = 0.0;

for(int i = 0; i < num_len; i++) {

  if(i != decimal_index) {

    interim_flt = (float)(num[i] - '0');

    return_flt = return_flt + interim_flt * pow(10.0,highest_order_exponent - ctr);
    ctr += 1;
  }
}

  return return_flt;

}


int main() {

float return_float = cstr_to_flt(test_num, expr_len);

std::cout << "Float is: " << return_float << std::endl;
  
return 0;
}

