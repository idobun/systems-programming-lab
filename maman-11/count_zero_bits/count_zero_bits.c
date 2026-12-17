/*MAMAN 11 QUES 2*/
/*the functuion converts a number to binary and returns the number of zeros */
/*convert the number to binary go through it and count zeros */
/*the function are:count_zero_bits */ 

#include <stdio.h>
int count_zero_bits(unsigned int num)/*the function */
{
	int i,count=0,all_bites=sizeof(unsigned int)*8;/*the variables*/
	
	for(i=0;i<all_bites;i++)/*a loop thatrun from the beginning tonumber of bits*/
	{
		if(((num>>i)&1)==0)/*move right bits and checkif the bit it 1 and if not increase the count*/
		{
			count++;/*every time a zero appears increase the number */
		}
	}
	return count;/*the number of times the digit zero appears */
}
int main()
{
	unsigned int x=0;
	printf("Number of zero bits in %u is %d \n",x,count_zero_bits(x));
	return 0;
}
