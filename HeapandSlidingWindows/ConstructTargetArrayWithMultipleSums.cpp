// 9 5 8
#include<bits/stdc++.h>
using namespace std;
/*
Brute Force 
On Each Step we find the sum of array and check if it will form the target array by putting sum at each index 
[1 1 1]
3 has 3 possiblitites 0 1 2
[1 1 3]
5 has 3 possibilities for idx = 2 for 3 and so on
so on each level possiblities  multiply by 3
SO Time Complexity is O(n^k)



Optimal is Think About [9 2 5]
If we make this 1 this is also one of the better approach 
so we will check if that array become a uniry array or not 

so how we know that what are the previous element?
What is given in the question is we add all the array element and replace it with some value that is already present
so largest is the sum of previous array 
so How we know that wat is present on that position before largest ?
totalsum = largest + remaining array elementsum 

remaining array element sum is also present in previous array also 

so largest is sum of some x element + remaining array element sum

So steps is 
1 find the total sum 
2 find largest 
3 subtract both sum-largest to get other element sum 
4 find x (value) at postion where largest is present  
5 Which is x = largest-other_element_sum
6 Now we reach on previous array so rather than again calculating the sum  of whole array again we just put it equal to x + other element sum
7 Now see this [100,1]
What we do is largest = 100 sum =101 other = 1 prev = 100-1 = 99 
[99,1]
largest = 99 sum =100 other = 1 prev = 99-1 = 98
Now what wew observe is if otheres is 1 we somehow get the answer so we return true 
and another thing also we observe is if n =100 it goes to 99 98 and so on
so what we do is largest-other which is gives me this 99 and 98 and so on 
But what is main goal ? reaching 1
so rather than subtracting we do modulous which give till which i will reach when i subtract it with any number
so if it become 1 its fine otherwise return 0

if largest is 1 than also we return true 

also if remaining sum = 0 we return false 
Why ? 
[89] this is the only way to get remaining sum = 0 when there is one element so if it is not one  it will never become one

see x = largest - others ,x is previous element at that index
x = 89 -0 = 89 so on prev also it same so thats why we return 0

Another largest-others or largest%others 
if they become 0 it means at some point rather than getting 1 we get 0 at that position so we return false

Another thing is largest<=others we return 0
Why ? 
[5,5]
sum = 10
largest = 5
remaining = 5
x = largest - remaining = 5-5 it will become zero so it will not become = 1

Another example is
[8,5,6]
sum = 19
largest = 8
remaining = 11
x = largest - remaining = 8 - 11 = -3 which never become = 1

Thats why we return 0 when largest<=others

See when we reach on previous array after removing the largest element at that position
the new element at that position is also max for some value
so we store it inside heap
*/
bool Solution(int argc, char const *argv[])
{
  vector<long> nums{9,3,5};
  priority_queue<int> q;
  long long sum = 0;
  for(int x:nums){
    q.push(x);
    sum +=x;
  }

  long long largest  = INT_MIN;
  int remaining;
  int x;
  
  while (true)
  {
    largest = q.top();
    q.pop();

    remaining = sum-largest;
    if (remaining==1 || largest==1)
    {
      return true;
    }
    
    x = largest%remaining;

    if (remaining==0 || largest<=remaining || largest%remaining==0)
    {
      return false;
    }

    //Store the current value of largest position
    q.push(x);
    sum = remaining+x;
  }
  
  return true;
}


int main(int argc, char const *argv[])
{
  /* code */
  return 0;
}
