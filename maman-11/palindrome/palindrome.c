/*MAMAN 11-QUES 1*/
/*the purpose of the program is:check if asentence is a palindrome with case
sensitivityand spaceomission*/
/*go through the array on the right and left and check if they similar*/
/*function are:palindrome*/
#include <stdio.h>
#include <string.h>
#define SIZE 80/*given from the ques*/
int palindrome(char s[])/* the function*/
{
	int left=0,right=0;/*left and right in array */
	while(right<SIZE && s[right]!='\0')/*right go to end of the array or stop in size*/
	{
		right++;/*comes to the end of the word */
	}
	right--;/* back to the last word*/
	if(right==0){/*the array empty */
		return -1;
	}
	while(left<right)/*a loop thatruns as long as the left is less than the rightat aposition*/
	{
		while(s[left]==' '){/*as long as there is space keep moving */
			left++;/*come right one step*/
		}
		while(s[right]==' '){/*as long as there is space keep moving */
 			right--;/*come left one step */
		}		
		if((s[left])!=(s[right]))/*not space and the sign no same*/
		{
			return 0;/*no palindrome */
		}
		left++;/*come right one step */
		right--;/*come left one step*/
	}
	return 1;/*palindrome */
}
		
int main()
{
	char s[]="a";
	if(palindrome(s))
	{
		printf("Its palindrome \n");
	}
	else
	{
		printf("Its no palindrome \n");
	}
	return 0;
}
	

