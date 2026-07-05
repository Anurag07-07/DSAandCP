#include<bits/stdc++.h>
using namespace std;

/*

Bhai, ab samajhte hain ki brute force se is **Sliding Window (Two Pointers)** ke optimization tak ka dimaag kaise lagaya gaya. Interviewer isi transition ko dhyan se sunta hai.

Chalo iski poori thinking process ko step-by-step decode karte hain.

---

## Optimization Socha Kaise Gaya? (The Intuition)

Brute force me dikkat kya thi? Ek baar phir purana example dekho: `nums = [2, 3, 1, 2, 4, 3]`, `target = 7`.

1. `i = 0` par humne plus kiya: `2 + 3 + 1 + 2 = 8` (Valid mila, length = 4)
2. `i = 1` par humne pichla sab bhool kar fir se shuru kiya: `3 + 1 + 2 + 4 = 10`

Yahan dhyan se dekho! Jab hum `i = 1` par gaye, toh humne beech ke elements `3 + 1 + 2` ko **fir se zero se plus karna shuru kiya**, jabki hum pehle hi unhe plus kar chuke the! Yeh bohot bada time waste hai.

### Dimag ki Batti Kaise Jali?

Kyunki array me **saare numbers positive** hain, iska matlab do baatein guaranteed hain:

* Window me aage se naya number add karoge $\rightarrow$ Sum **badhega**.
* Window me peeche se purana number nikaaloge $\rightarrow$ Sum **ghatega**.

Toh humne socha: Kyun na hum ek **Sliding Window (Rassi)** bana lein?

* Hum `right` pointer ko aage badha kar naye elements tab tak add karenge jab tak `sum >= target` na ho jaye.
* Jaise hi `sum >= target` ho gaya (matlab window valid ho gayi), hum wahin nahi rukenge. Hume toh **sabse chhota (minimum)** subarray chahiye!
* Toh hum apni window ko left side se chhota (`left++`) karne ki koshish karenge aur check karenge: *"Kya `left` wala element nikaalne ke baad bhi hamara `sum >= target` rehta hai?"* Agar haan, toh hamari length aur chhoti ho gayi!

Is tarah hum bina kisi element ko dubara loop kiye, poore array ko ek hi go me check kar sakte hain.

---

## C++ Optimized Code ($O(N)$)

```cpp
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size();
        int minLength = INT_MAX; // Shuru me infinity set kiya
        int current_sum = 0;
        int left = 0;

        // right pointer se window ko badhate jao
        for (int right = 0; right < n; right++) {
            current_sum += nums[right]; // Naya element sum me add karo

            // Jaise hi sum target ke barabar ya bada ho jaye, window ko chhota karo
            while (current_sum >= target) {
                // Pehle apni current valid window ki length update karo
                minLength = min(minLength, right - left + 1);

                // Left se element ko minus karo aur left pointer ko aage badhao
                current_sum -= nums[left];
                left++;
            }
        }

        // Agar minLength change nahi hui, matlab koi valid subarray nahi mila, toh 0 return karo
        return (minLength == INT_MAX) ? 0 : minLength;
    }
};

```

---

## Dry Run: Khul Kar Dekho Ye Kaam Kaise Karta Hai

`nums = [2, 3, 1, 2, 4, 3]`, `target = 7`
Shuru me: `left = 0`, `current_sum = 0`, `minLength = INT_MAX`

* **`right = 0` (Element: 2):** `current_sum = 2`. ($\not\ge 7$), `while` loop nahi chalega.
* **`right = 1` (Element: 3):** `current_sum = 2 + 3 = 5`. ($\not\ge 7$).
* **`right = 2` (Element: 1):** `current_sum = 5 + 1 = 6`. ($\not\ge 7$).
* **`right = 3` (Element: 2):** `current_sum = 6 + 2 = 8`. **Bingo!** ($8 \ge 7$).
* *While loop chalega:*
* `minLength = min(INT_MAX, 3 - 0 + 1) = 4` (Subarray: `[2, 3, 1, 2]`)
* `current_sum -= nums[left]` $\rightarrow$ `8 - 2 = 6`
* `left++` (ab `left = 1`)


* Ab `current_sum = 6` ($\not\ge 7$), loop se bahar.


* **`right = 4` (Element: 4):** `current_sum = 6 + 4 = 10`. **Bingo!** ($10 \ge 7$).
* *While loop chalega (Baar 1):*
* `minLength = min(4, 4 - 1 + 1) = 4` (Subarray: `[3, 1, 2, 4]`)
* `current_sum -= nums[1]` $\rightarrow$ `10 - 3 = 7`
* `left++` (ab `left = 2`)


* *While loop chalega (Baar 2 - Kyunki abhi bhi $7 \ge 7$ hai!):*
* `minLength = min(4, 4 - 2 + 1) = 3` (Subarray: `[1, 2, 4]`) -> *Length aur chhoti ho gayi!*
* `current_sum -= nums[2]` $\rightarrow$ `7 - 1 = 6`
* `left++` (ab `left = 3`)


* Ab `current_sum = 6`, loop se bahar.


* **`right = 5` (Element: 3):** `current_sum = 6 + 3 = 9`. **Bingo!** ($9 \ge 7$).
* *While loop chalega (Baar 1):*
* `minLength = min(3, 5 - 3 + 1) = 3` (Subarray: `[2, 4, 3]`)
* `current_sum -= nums[3]` $\rightarrow$ `9 - 2 = 7`
* `left++` (ab `left = 4`)


* *While loop chalega (Baar 2 - Kyunki $7 \ge 7$ hai!):*
* `minLength = min(3, 5 - 4 + 1) = 2` (Subarray: `[4, 3]`) -> *Aur chhoti length mili!*
* `current_sum -= nums[4]` $\rightarrow$ `7 - 4 = 3`
* `left++` (ab `left = 5`)


* Ab `current_sum = 3`, loop se bahar.



**Final Answer:** `minLength = 2`.

---

## Complexity Analysis

> **Time Complexity:** $O(N)$
> Log aksar sochte hain ki loop ke andar `while` loop hai toh $O(N^2)$ hoga. Par aisa nahi hai! Dhyan se dekho, `right` pointer poore array me ek-ek karke aage badha ($N$ baar). Aur `left` pointer ne bhi poore algorithm me sirf shuruat se aage ki taraf hi safar kiya, woh kabhi peeche nahi lauta. Har element maximum ek baar window me add hota hai aur ek baar subtract. Toh total operations $2N$ hote hain, jise hum **$O(N)$** kehte hain.

* **Space Complexity:** $O(1)$ — Humne koi extra space use nahi kiya, sirf pointers aur variables ka khel hai.

*/

int MinimumSizeSubarraySum(vector<int>& nums,int k){
  // Brute
  // int n = nums.size();
  // int max_sum = INT_MIN;
  // int len = -1;
  // for (int i = 0; i < n; i++)
  // {
  //   int sum = 0;
  //   for (int j = i; j < n; j++)
  //   {
  //     sum+=nums[j];
  //     if (sum<max_sum){
  //       max_sum = sum;
  //       len = j-i+1;
  //     }
  //   }
    
  // }
  // cout<<"The Length is "<<len<<endl;

  //Optimal Sliding Window
  int n = nums.size();
  int sum = 0;
  int total = INT_MAX;
  int start = 0;
  int end = 0;
  while (end<n)
  {
    sum+=nums[end];

    while (sum>=k)
    {
      total = min(total,end-start+1);
      sum -= nums[start++];
    }
    
    end++;
  }
  
  return total == INT_MAX ? 0 : total;
}

/*



Arey haan bhai, ye le C++ mein!

C++ mein ek mast optimization tip ye hai ki `unordered_map` ki jagah hum **`vector<int>` (size 128)** use karenge. Kyunki characters ASCII hote hain, toh direct indexing se hashing ka overhead bach jata hai aur code bohot zyada fast chalta hai.

Ye raha tera exact wahi logic C++ mein:

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <climits>

using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        if (s.empty() || t.empty()) return "";

        // t ke characters ki frequency store karne ke liye array
        vector<int> target_map(128, 0);
        for (char c : t) {
            target_map[c]++;
        }

        // Kitne UNIQUE characters match karne hain
        int required = 0;
        for (int count : target_map) {
            if (count > 0) required++;
        }

        // Current window ke characters ki frequency track karne ke liye
        vector<int> window_map(128, 0);
        
        int left = 0, right = 0;
        int formed = 0; // Kitne unique characters target frequency se match ho chuke hain

        int min_len = INT_MAX;
        int start_idx = -1; // Substring nikalne ke liye starting index track karenge

        while (right < s.length()) {
            char c = s[right];
            window_map[c]++;

            // Agar character ki frequency target frequency se match kar gayi
            if (target_map[c] > 0 && window_map[c] == target_map[c]) {
                formed++;
            }

            // Jaise hi window valid ho jaye, use left se shrink karne ka try karo
            while (left <= right && formed == required) {
                char left_char = s[left];

                // Agar current window ab tak ki sabse choti hai, toh save karlo
                if (right - left + 1 < min_len) {
                    min_len = right - left + 1;
                    start_idx = left;
                }

                // Left pointer ko aage badhao aur frequency kam karo
                window_map[left_char]--;
                
                // Agar koi zaroori character requirement se kam ho gaya, toh formed ko ghatado
                if (target_map[left_char] > 0 && window_map[left_char] < target_map[left_char]) {
                    formed--;
                }
                left++;
            }
            right++;
        }

        // Agar start_idx update nahi hua matlab koi valid window nahi mili
        return start_idx == -1 ? "" : s.substr(start_idx, min_len);
    }
};

```

### Kuch Khaas Baat C++ Ke Liye:

1. **`s.substr(start_idx, min_len)`**: Python ki tarah isme slicing direct nahi hoti, isliye hum sirf `start_idx` aur `min_len` ko update karte rehte hain aur end mein poori string mein se ek hi baar substring nikalte hain. Isse extra memory aur time dono bachta hai.
2. **Fast I/O**: Agar LeetCode par chala raha hai toh class ke upar `ios_base::sync_with_stdio(false); cin.tie(NULL);` likh dena, beats 100% waali speed aayegi!

Arey bahut sahi soch hai teri! Do alag-alag arrays (`target_map` aur `window_map`) rakhne ki jagah hum **sirf ek single array** se bhi poora kaam chala sakte hain. Isse code aur chota ho jata hai aur space bhi aadhi lagti hai.

Iska main logic yeh hai:

* **Positive value ($> 0$):** Ka matlab hai hamein abhi is character ki zaroorat hai.
* **Negative ya Zero value ($\le 0$):** Ka matlab hai hamare paas ye character pehle se hi kaafi hai ya fir ye extra character hai.

---

### Single Array Approach Kaise Kaam Karegi?

1. Pehle `t` ke saare characters ke liye array mein frequency `++` kar do.
2. Ek `required_count` variable rakho jisme `t.length()` store hoga (yaani total kitne characters dhoodhne hain).
3. Jab `right` pointer aage badhega:
* Agar character ka count `> 0` hai, toh `required_count` ko kam karo (kyunki hamein hamara zaroori banda mil gaya).
* Har baar character ka count `--` karte jao (jo `t` mein nahi hain, unka count negative chala jayega).


4. Jab `required_count == 0` ho jaye (valid window):
* Apna answer update karo.
* `left` wale character ko nikalne ke liye uska count `++` karo.
* Agar `++` karne ke baad uska count `> 0` ho jata hai, iska matlab ek zaroori character window se bahar chala gaya, toh `required_count` ko wapas badhao.



---

### Clean C++ Code (Using 1 Array)

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <climits>

using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        if (s.empty() || t.empty()) return "";

        // Sirf EK array dono kaam sambhalega
        vector<int> freq(128, 0);
        
        // t ke characters ke liye frequency badhao
        for (char c : t) {
            freq[c]++;
        }

        int left = 0, right = 0;
        int required_count = t.length(); // Total kitne characters match karne hain
        int min_len = INT_MAX;
        int start_idx = -1;

        while (right < s.length()) {
            // Agar freq > 0 hai, matlab ye character t ka hai aur hamein chahiye tha
            if (freq[s[right]] > 0) {
                required_count--;
            }
            
            // Har character ki frequency ko kam karte jao
            freq[s[right]]--;

            // Jab required_count == 0 ho jaye, matlab saare characters mil gaye
            while (required_count == 0) {
                // Choti window mile toh answer update karo
                if (right - left + 1 < min_len) {
                    min_len = right - left + 1;
                    start_idx = left;
                }

                // Left pointer wale character ko window se nikal rahe hain, toh count wapas badhao
                freq[s[left]]++;
                
                // Agar count 0 se bada ho gaya, matlab zaroori character missing ho gaya hai
                if (freq[s[left]] > 0) {
                    required_count++;
                }
                left++;
            }
            right++;
        }

        return start_idx == -1 ? "" : s.substr(start_idx, min_len);
    }
};

```

### Iska Fayda Kya Hua?

* **Space Optimization:** Pehle hum do arrays bana rahe the, ab sirf ek array (128 integers ka) lag raha hai, jo ki memory mein na ke barabar hai.
* **Code Redundancy Khatam:** `formed == required` waala double check hat gaya, ab seedhe total length (`required_count`) track ho rahi hai, jisse operations kam ho jaate hain aur code fast chalta hai.

*/

// string MinimumWindowSubstring(string s,string t){
//   //Brute 
//   //Store all substring
//   // int n = s.length();
//   // unordered_map<string,int> mp;
//   // for (int i = 0; i < n; i++)
//   // {
//   //   string s;
//   //   for (int j = 0; j < n; j++)
//   //   {
//   //     s+=s[j];
//   //     mp[s]=j-i+1;
//   //   }
    
//   // }

//   // for(auto &i:mp){
//   //   if (i.first==t)
//   //   {
//   //     return i.first;
//   //   }
//   // }
//   // return "";  

//   //Optimal
//   //Sliding Window 
//   // Window Increases => Till T all character is not there 
//   // Window Decreases => Till T one character is not missing
  
//   // unordered_map<char,int> mp; //or
//   vector<int> mp(256,0);
//   for (int i = 0; i < t.size(); i++)
//     mp[t[i]]++;
  
//   int start = 0;
//   int end = 0;
//   int ans = INT_MAX;
//   int index = -1;
//   int n = s.size();
//   int total = 0;
//   while (end<n)
//   {
//     mp[s[end]]--;
//     if (mp[s[end]]>=0)
//     total--;
//     while (!total && start<=end)
//     {
//       if (ans>end-start+1)
//       {
//         ans = end-start+1;
//         index = start;
//       }
//       mp[s[start]]++;
//       if (mp[s[start]]>0)
//         total++;
//       start++;
//     }
//     end++;
//   }

//   if (index==-1)
//   {
//     return "";
//   }

//   string str = "";
//   for (int i = 0; i < index+ans; i++)
//   {
//     str+=s[i];
//   }
//   return str;   
// }



int main(int argc, char const *argv[])
{
  vector<int> nums{2,3,1,2,4,3};
  return 0;
}
