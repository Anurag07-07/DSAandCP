**Zero Subarray Sum** (LeetCode 560 ka variation / *Subarray with 0 Sum*) ek bohot hi iconic problem hai. Yeh problem interviews me isliye puchi jaati hai kyunki ye **Prefix Sum** aur **Hashing (Unordered Map/Set)** ka ek deadly combination use karti hai.

Aaiye isko hamare standard framework se samajhte hain: **Problem $\rightarrow$ Brute Force $\rightarrow$ Post-Mortem $\rightarrow$ Optimal Approach.**

---

### 📋 Problem Statement

Aapko ek array diya gaya hai jisme positive aur negative dono tarah ke integers ho sakte hain. Aapko batana hai ki kya is array me koi aisa **subarray** (continuous part of array) hai jiska **Sum exact 0** ho?

**Example:**
`arr = [4, 2, -3, 1, 6]`

* Agar hum index 1 se index 3 tak ke elements ko dekhein: `[2, -3, 1]`
* Inka sum kya hoga? $2 + (-3) + 1 = \mathbf{0}$.
* **Output:** `true` (Yes, zero sum subarray exists).

---

### 1. Brute Force Approach (All Subarrays Check)

#### Brute Force Sochne Ka Tarika:

Humara dimaag sabse pehle simple sochega: "Main saare possible subarrays generate kar leta hoon do nested loops chalakar. Outer loop `i` subarray ka start point track karega aur inner loop `j` end point track karega. Har step par main elements ko jodta jaunga. Agar kisi bhi point par sum `0` mil gaya, toh `true` return kar dunga."

#### C++ Code (Brute Force):

```cpp
#include <iostream>
#include <vector>
using namespace std;

bool hasZeroSumSubarrayBrute(vector<int>& arr) {
    int n = arr.size();
    
    // Outer loop for starting point
    for (int i = 0; i < n; i++) {
        int current_sum = 0;
        
        // Inner loop for ending point
        for (int j = i; j < n; j++) {
            current_sum += arr[j];
            
            if (current_sum == 0) {
                return true; // Zero sum mil gaya!
            }
        }
    }
    return false;
}

```

#### Brute Force ki Complexities:

* **Time Complexity:** $\mathbf{O(N^2)}$ do nested loops ki wajah se.
* **Dikkat:** Agar array ka size $N = 10^5$ hai, toh $O(N^2)$ ka matlab $10^{10}$ operations, jo absolute TLE (Time Limit Exceeded) dega. Interviewer kahega, *"Bina do loops ke single pass $O(N)$ me karke dikhao."*

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem

#### Step 1: Pattern ko Observe Karo (Prefix Sum Technique)

Chalo array ke elements ko ek-ek karke jodte hain aur har step ka total sum (jise hum **Prefix Sum** kehte hain) likhte hain.
`arr = [4, 2, -3, 1, 6]`

* Shuruwat me Prefix Sum = `0`
* Element `4` aaya $\rightarrow$ Prefix Sum = `4`
* Element `2` aaya $\rightarrow$ Prefix Sum = $4 + 2 =$ **`6`**
* Element `-3` aaya $\rightarrow$ Prefix Sum = $6 + (-3) = 3$
* Element `1` aaya $\rightarrow$ Prefix Sum = $3 + 1 =$ **`6`** <-- *Aha! Moment!*
* Element `6` aaya $\rightarrow$ Prefix Sum = $6 + 6 = 12$

#### Step 2: The Hidden Logic

Dhyan se dekho! Prefix sum pehle `6` bana tha, aur thoda aage badhne ke baad wo **fir se `6` ban gaya**.
Aisa kyun hua? Ek sum `6` tha, usme humne beech ke kuch elements jode, aur answer fir se `6` hi reh gaya. Iska saaf matlab hai ki **beech me jo elements aaye unka net contribution (sum) zero (0) tha!**

Toh rule kya bana? **Agar Prefix Sum kabhi bhi dobara repeat hota hai, toh iska matlab un dono points ke beech me ek zero-sum subarray exist karta hai.**
*(Ek aur case: Agar Prefix Sum khud `0` ban jaye, toh iska matlab shuruwat se lekar wahan tak ka sum hi 0 hai).*

#### Step 3: Tool Selection

Hume har step par check karna hai: "Kya ye naya prefix sum main pehle dekh chuka hoon?" Kisi purani dekhi hui value ko instantly ($O(1)$ me) dhoondne ke liye kaun sa data structure bana hai? **Hash Set (`unordered_set`)**!

---

### 🚀 The Optimal Solution (Using Prefix Sum + Hash Set)

1. Ek `unordered_set` banao jo hamare dekhe hue prefix sums ko store karega.
2. Array par single loop chalao aur `prefixSum` ko update karte jao.
3. Har step par check karo:
* Kya `prefixSum == 0` hai? Agar haan, toh `true` return karo.
* Kya ye `prefixSum` hamare set me pehle se maujood hai? Agar haan (repeat hua), toh `true` return karo.


4. Agar dono nahi hain, toh us `prefixSum` ko set me insert kar do aur aage badho.

#### C++ Code (Optimal Approach):

```cpp
#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

bool hasZeroSumSubarrayOptimal(vector<int>& arr) {
    unordered_set<int> prefixSums;
    int prefixSum = 0;

    for (int num : arr) {
        prefixSum += num;

        // Condition 1: Agar prefix sum khud 0 ho jaye (starts from index 0)
        // Condition 2: Agar prefix sum set me pehle se exist karta hai (repeat hua)
        if (prefixSum == 0 || prefixSums.find(prefixSum) != prefixSums.end()) {
            return true;
        }

        // Current prefix sum ko set me daalo
        prefixSums.insert(prefixSum);
    }

    return false; // Agar poora loop khatam ho jaye aur kuch na mile
}

int main() {
    vector<int> arr = {4, 2, -3, 1, 6};
    
    if (hasZeroSumSubarrayOptimal(arr)) {
        cout << "Optimal Output: True (Zero sum subarray exists)" << endl;
    } else {
        cout << "Optimal Output: False" << endl;
    }
    return 0;
}

```

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* Hum array par sirf ek single pass (ek loop) maar rahe hain.
* Set me `find()` aur `insert()` operations average case me **$O(1)$** time lete hain.
* Isiliye total time complexity linear $O(N)$ ho gayi, jo brute force ke $O(N^2)$ se laakh guna fast hai.


* **Space Complexity:** $\mathbf{O(N)}$ kyunki worst case me agar saare prefix sums unique hain, toh hume unhe set me store karne ke liye $N$ space chahiye hoga.

**Pro-Tip (Extension):** Agar interviewer bole ki *"Sirf true/false mat batao, mujhe count batao ki kitne zero-sum subarrays hain ya fir unke indices print karo,"* toh `unordered_set` ki jagah **`unordered_map<int, vector<int>>`** ya **`unordered_map<int, int>`** use kar lena taaki tum frequencies aur indices ko track kar sako!



Yeh problem pehle wale **Zero Subarray Sum** ka hi ek bada bhai hai (LeetCode 560: **Subarray Sum Equals K**). Zero sum ke case me hum sirf check kar rahe the ki prefix sum repeat ho raha hai ya nahi, par yahan hume batana hai ki total **kitne** aise subarrays hain jinka sum exact $K$ ke barabar hai.

Aaiye isko bilkul crystalline clear tarike se samajhte hain.

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Aapko un **total subarrays ka count** return karna hai jinka sum exact `k` ke barabar ho.

**Example:**
`nums = [1, 2, 3]`, `k = 3`

* Subarray `[1, 2]` ka sum = $1 + 2 = 3$ (Count = 1)
* Subarray `[3]` ka sum = $3$ (Count = 2)
* **Output:** `2`

---

### 1. Brute Force Approach (All Subarrays Check)

#### Brute Force Sochne Ka Tarika:

Hum do nested loops chalayenge. Outer loop subarray ka starting point fix karega, aur inner loop end point ko aage badhate hue sum calculate karega. Jaise hi `current_sum == k` hoga, hum apne count ko `+1` kar denge.

#### C++ Code (Brute Force):

```cpp
int subarraySumBrute(vector<int>& nums, int k) {
    int count = 0;
    int n = nums.size();
    
    for (int i = 0; i < n; i++) {
        int current_sum = 0;
        for (int j = i; j < n; j++) {
            current_sum += nums[j];
            if (current_sum == k) {
                count++;
            }
        }
    }
    return count;
}

```

#### Complexities:

* **Time Complexity:** $\mathbf{O(N^2)}$
* **Dikkat:** Agar array ka size $10^5$ ho jaye, toh ye code TLE dega. Yahan positive aur negative dono numbers ho sakte hain, isliye hum sliding window bhi nahi laga sakte (kyunki window shrink/expand karne ka koi clear trend nahi milega). Humey **Prefix Sum + Hashing** ka hi sahara lena padega.

---

### 🧠 Optimal Tak Ka Post-Mortem (The Math Behind It)

Chalo man lete hain ki hum array me ghum rahe hain aur kisi point par hamara ab tak ka total sum (**Current Prefix Sum**) hai `cumSum`. Hum chahte hain ki hume ek aisa subarray mile jiska sum exact `k` ho aur wo isi current point par end ho raha ho.

Agar is pure subarray ka sum `cumSum` hai, aur aakhiri wale part ka sum `k` hai, toh bache hue shuruwaati part ka sum kya hona chahiye?


$$\text{Pichla Prefix Sum} = \text{cumSum} - k$$

**The Core Logic:** Agar hum current index par hain aur hamara total sum `cumSum` hai, toh hum bas yeh check karenge ki **kya `cumSum - k` naam ka prefix sum pehle kabhi aaya hai?** Agar wo pehle $X$ baar aa chuka hai, iska matlab wahan se lekar ab tak $X$ naye valid subarrays ban chuke hain jin ka sum exact `k` hai!

---

### 🚀 The Optimal Solution (Using Hash Map)

Hum ek `unordered_map<int, int>` ka use karenge jo har ek prefix sum ki **frequency (wo kitni baar aaya hai)** ko store karega.

#### C++ Code (Optimal Approach):

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int subarraySumOptimal(vector<int>& nums, int k) {
    // map<prefix_sum, frequency>
    unordered_map<int, int> prefixSumMap;
    
    // Base Case: Agar cumSum - k == 0 ho jaye, toh uski frequency pehle se 1 honi chahiye
    prefixSumMap[0] = 1;
    
    int cumSum = 0;
    int count = 0;
    
    for (int num : nums) {
        cumSum += num; // Current prefix sum update karo
        
        int remove = cumSum - k;
        
        // Agar cumSum - k pehle aa chuka hai, toh uski frequency ko count me add karo
        if (prefixSumMap.find(remove) != prefixSumMap.end()) {
            count += prefixSumMap[remove];
        }
        
        // Current cumSum ki frequency map me badhao
        prefixSumMap[cumSum]++;
    }
    
    return count;
}

int main() {
    vector<int> nums = {3, 4, 7, 2, -3, 1, 4, 2};
    int k = 7;
    cout << "Total Subarrays: " << subarraySumOptimal(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Karke Dekhte Hain

`nums = [3, 4, 7]`, `k = 7`

* Shuruwat me: `map = {0: 1}`, `cumSum = 0`, `count = 0`

1. **num = 3:**
* `cumSum = 3`
* `remove = 3 - 7 = -4`. Map me `-4` nahi hai.
* Map updates: `{0:1, 3:1}`


2. **num = 4:**
* `cumSum = 3 + 4 = 7`
* `remove = 7 - 7 = 0`. Map me `0` hai with frequency `1`! $\rightarrow$ `count += 1` (`count = 1`)
* Map updates: `{0:1, 3:1, 7:1}`


3. **num = 7:**
* `cumSum = 7 + 7 = 14`
* `remove = 14 - 7 = 7`. Map me `7` hai with frequency `1`! $\rightarrow$ `count += 1` (`count = 2`)
* Map updates: `{0:1, 3:1, 7:1, 14:1}`



* **Final Count:** `2` (Subarrays hain `[3, 4]` aur `[7]`).

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — Hum pure array par sirf ek baar iterate kar rahe hain. Map me `find()` aur insertion average case me $O(1)$ lete hain.
* **Space Complexity:** $\mathbf{O(N)}$ — Worst case me agar saare prefix sums unique hain, toh map $N$ elements store karega.




Arey wah! Tumne bilkul wahi problem pakdi jo pichle response me humne discuss ki thi: **Subarrays with XOR equal to K** (aksar InterviewBit ya LeetCode premium par *Subarrays with Given XOR* naam se milti hai).

Chalo isko ekdum standard format me code aur proper dry run ke saath samajhte hain taaki interview me agar ye aaye toh tum smoothly crack kar sako.

---

### 📋 Problem Statement

Aapko ek integer array `A` aur ek integer `B` (ya `K`) diya gaya hai. Aapko un **total subarrays ka count** return karna hai jinka XOR sum exact `B` ke barabar ho.

**Example:**
`A = [4, 2, 2, 6, 4]`, `B = 6`

* Subarrays: `[4, 2]`, `[6]`, `[2, 2, 6]`, aur `[4, 2, 2, 6, 4]` ka poora subset evaluate karne par hume **4** valid subarrays milte hain.
* **Output:** `4`

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalayenge. Outer loop `i` subarray ka start point fix karega aur inner loop `j` end point ko aage badhate hue XOR sum calculate karega. Jaise hi `current_xor == B` hoga, count badha denge.

```cpp
int solveBrute(vector<int> &A, int B) {
    int count = 0;
    int n = A.size();
    for (int i = 0; i < n; i++) {
        int current_xor = 0;
        for (int j = i; j < n; j++) {
            current_xor ^= A[j];
            if (current_xor == B) {
                count++;
            }
        }
    }
    return count;
}

```

* **Time Complexity:** $O(N^2)$ — $N = 10^5$ hone par TLE dega.

---

### 🧠 Optimal Approach Tak Ka Post-Mortem (Prefix XOR + Hashing)

Iska optimal solution bilkul *Subarray Sum Equals K* jaisa hi hai, bas subtraction ($-$) ki jagah **XOR ($\oplus$)** ki properties lagti hain.

#### 🧮 Core Mathematical Logic:

Maan lo hum array me aage badh rahe hain aur shuruwat se lekar ab tak ka total XOR (**Current Prefix XOR**) hai `XR`. Hum ek aisa subarray dhoond rahe hain jiska XOR exact `B` ho.

Agar is pure chunk ka XOR `XR` hai aur pichle kisi point tak ka XOR `Y` tha, toh beech wale subarray ka XOR `B` tabhi hoga jab:


$$Y \oplus B = XR$$

Ab XOR ki property hoti hai ki agar dono taraf same number se XOR kar dein, toh wo cancel ho jata hai ($B \oplus B = 0$). Toh hum dono side `B` se XOR kar dete hain:


$$Y \oplus B \oplus B = XR \oplus B$$

$$Y = XR \oplus B$$

**Conclusion:** Humey bas har step par check karna hai ki **`XR ^ B` naam ka prefix XOR pehle kitni baar aa chuka hai.** Jitni baar aaya hoga, utne hi naye valid subarrays ban rahe honge!

---

### 🚀 C++ Code (The Optimal Solution)

Hum ek `unordered_map<int, int>` ka use karenge jo har ek prefix XOR ki **frequency** store karega.

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int solveOptimal(vector<int> &A, int B) {
    // map<prefix_xor, frequency>
    unordered_map<int, int> xorMap;
    
    // Base Case: Agar current prefix XOR khud B ke barabar ho jaye (XR ^ B == 0)
    xorMap[0] = 1;
    
    int xr = 0;
    int count = 0;
    
    for (int num : A) {
        // Step 1: Current Prefix XOR update karo
        xr = xr ^ num;
        
        // Step 2: Check karo kya target (xr ^ B) pehle map me aaya hai?
        int target = xr ^ B;
        if (xorMap.find(target) != xorMap.end()) {
            count += xorMap[target];
        }
        
        // Step 3: Current prefix XOR ki frequency map me badhao
        xorMap[xr]++;
    }
    
    return count;
}

int main() {
    vector<int> A = {4, 2, 2, 6, 4};
    int B = 6;
    cout << "Total Subarrays: " << solveOptimal(A, B) << endl;
    return 0;
}

```

---

### 🔍 Dry Run: Element by Element Trace

`A = [4, 2, 2, 6, 4]`, `B = 6`. Initial state: `map = {0: 1}`, `xr = 0`, `count = 0`

1. **num = 4:**
* `xr = 0 ^ 4 = 4`
* `target = 4 ^ 6 = 2`. Map me `2` nahi hai.
* Map updates: `{0:1, 4:1}`


2. **num = 2:**
* `xr = 4 ^ 2 = 6`
* `target = 6 ^ 6 = 0`. Map me `0` hai with frequency `1`! $\rightarrow$ `count += 1` (`count = 1`)
* Map updates: `{0:1, 4:1, 6:1}`


3. **num = 2:**
* `xr = 6 ^ 2 = 4`
* `target = 4 ^ 6 = 2`. Map me `2` nahi hai.
* Map updates: `{0:1, 4:2, 6:1}`


4. **num = 6:**
* `xr = 4 ^ 6 = 2`
* `target = 2 ^ 6 = 4`. Map me `4` hai with frequency `2`! $\rightarrow$ `count += 2` (`count = 3`)
* Map updates: `{0:1, 4:2, 6:1, 2:1}`


5. **num = 4:**
* `xr = 2 ^ 4 = 6`
* `target = 6 ^ 6 = 0`. Map me `0` hai with frequency `1`! $\rightarrow$ `count += 1` (`count = 4`)
* Map updates: `{0:1, 4:2, 6:2, 2:1}`



* **Final Count:** `4`

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — Hum pure array par sirf ek baar loop chala rahe hain aur `unordered_map` ka average lookup time $O(1)$ hota hai.
* **Space Complexity:** $\mathbf{O(N)}$ — Worst case me saare unique prefix XORs ko store karne ke liye hash map me linear space lagega.



**Subarray Product Less Than K** (LeetCode 713) ek bohot hi interesting problem hai. Yeh problem humne abhi tak jo Prefix Sum/XOR waale problems dekhe hain, unse **bilkul alag** hai.

Kyun? Kyunki product ke case me prefix hash map kaam nahi karta (divisions aur decimal precision ki dikkaten aati hain). Lekin is problem me ek bohot bada hidden jackpot constraint diya hota hai: **Array ke saare elements strictly positive integers ($> 0$) hote hain.**

Jab array strictly positive ho, toh elements ko multiply karne par product hamesha strictly badhega (ya wahi rahega), aur elements ko hatane par product hamesha ghtega. Yeh monotocity hume ek hi shaandar data structure/pattern ki yaad dilati hai—**Sliding Window (Two Pointers Technique)**!

Aaiye isko hamare standard framework se samajhte hain.

---

### 📋 Problem Statement

Aapko ek positive integers ka array `nums` aur ek integer `k` diya gaya hai. Aapko un **total contiguous subarrays ka count** batana hai jinka product strictly **less than k** ($< k$) ho.

**Example:**
`nums = [10, 5, 2, 6]`, `k = 100`

* Subarrays: `[10]`, `[5]`, `[2]`, `[6]`, `[10, 5]`, `[5, 2]`, `[2, 6]`, `[5, 2, 6]`
* In sabhi 8 subarrays ka product 100 se chhota hai.
* **Output:** `8`

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalayenge. Outer loop `i` subarray ka start point fix karega aur inner loop `j` product calculate karte hue aage badhega. Jaise hi product $\ge k$ ho jayega, hum inner loop ko break kar denge kyunki aage positive numbers multiply hone par product aur badhega hi.

```cpp
int numSubarrayProductLessThanKBrute(vector<int>& nums, int k) {
    if (k <= 1) return 0;
    int count = 0;
    int n = nums.size();
    
    for (int i = 0; i < n; i++) {
        long long product = 1;
        for (int j = i; j < n; j++) {
            product *= nums[j];
            if (product < k) {
                count++;
            } else {
                break; // Product k se bada ya barabar ho gaya, aage mat jao
            }
        }
    }
    return count;
}

```

* **Time Complexity:** $O(N^2)$ — Worst case me (agar $k$ bohot bada ho) ye saare pairs check karega, jo large arrays ke liye TLE dega.

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem (Sliding Window Magic)

#### Step 1: Window Ko Kaise Expand Aur Shrink Karein?

Hum do pointers maintain karenge: `left = 0` aur `right = 0`. Humara `right` pointer window ko expand karega aur `left` pointer window ko shrink karega.

1. Hum `right` pointer ko ek-ek karke aage badhayenge aur elements ko `current_product` me multiply karte jayenge.
2. Agar kisi point par `current_product >= k` ho jata hai, toh hum tab tak `left` wale element se product ko **divide** karenge aur `left++` karenge, jab tak hamara `current_product < k` nahi ho jata.

#### Step 2: The Core Mathematics (Subarrays Count Kaise Karein?)

Har step par jab hamari window `[left, right]` valid ho jati hai (yaani product $< k$), toh is window ke andar **kitne naye valid subarrays** ban rahe hain jo `right` index par khatam hote hain?

Chalo ek chota sa example dekhte hain:
Maan lo window me elements hain `[5, 2]` jahan `left = 1` aur `right = 2`.

* `right` par end hone wale valid subarrays kaun se hain? `[2]` aur `[5, 2]`.
* Total kitne hue? **2**.
* Agar hum window ka size nikaalein: $\text{right} - \text{left} + 1 \implies 2 - 1 + 1 = \mathbf{2}$!

**The Golden Formula:** Har ek valid window state par, jitne elements window ke andar hote hain ($\text{right} - \text{left} + 1$), utne hi naye valid subarrays bante hain jo current `right` element par end ho rahe hote hain. Hum bas har step par is size ko total `count` me add karte jayenge!

---

### 🚀 C++ Code (The Optimal Solution)

```cpp
#include <iostream>
#include <vector>
using namespace std;

int numSubarrayProductLessThanK(vector<int>& nums, int k) {
    // Edge Case: Kyunki elements positive integers hain (>=1), 
    // toh minimum product 1 hoga. Agar k <= 1 hai, tohstrictly less than k (yani <1) 
    // product hona impossible hai.
    if (k <= 1) return 0;

    int count = 0;
    long long current_product = 1;
    int left = 0;

    // Right pointer pure array par slide karega
    for (int right = 0; right < nums.size(); right++) {
        // Step 1: Current element ko product me shamil karo
        current_product *= nums[right];

        // Step 2: Agar product K se bada ya barabar ho jaye, window ko left se shrink karo
        while (current_product >= k && left <= right) {
            current_product /= nums[left];
            left++;
        }

        // Step 3: Valid window size ko count me add karo
        count += (right - left + 1);
    }

    return count;
}

int main() {
    vector<int> nums = {10, 5, 2, 6};
    int k = 100;
    cout << "Total Subarrays: " << numSubarrayProductLessThanK(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run: Window Kaise Move Hui?

`nums = [10, 5, 2, 6]`, `k = 100`. Initial state: `left = 0`, `product = 1`, `count = 0`

1. **right = 0 (num = 10):**
* `product = 1 * 10 = 10` ($< 100$, Valid!)
* `count += (0 - 0 + 1) = 1` (Subarray: `[10]`)


2. **right = 1 (num = 5):**
* `product = 10 * 5 = 50` ($< 100$, Valid!)
* `count += (1 - 0 + 1) = 2` $\rightarrow$ `count = 3` (Subarrays: `[5]`, `[10, 5]`)


3. **right = 2 (num = 2):**
* `product = 50 * 2 = 100` ($\ge 100$, **Invalid!**)
* **While Loop Runs:** `product /= nums[left]` $\implies 100 / 10 = 10$. `left` becomes 1.
* Now `product = 10` ($< 100$, Valid!)
* `count += (2 - 1 + 1) = 2` $\rightarrow$ `count = 5` (Subarrays: `[2]`, `[5, 2]`)


4. **right = 3 (num = 6):**
* `product = 10 * 6 = 60` ($< 100$, Valid!)
* `count += (3 - 1 + 1) = 3` $\rightarrow$ `count = 8` (Subarrays: `[6]`, `[2, 6]`, `[5, 2, 6]`)



* **Final Count:** `8`

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* Dikhne me yahan nested loops (`for` ke andar `while`) lag rahe hain, par dhyan se dekho—`right` pointer array par ek baar aage badhta hai, aur `left` pointer bhi maximum poore array me sirf ek hi baar aage badh sakta hai (`left++`).
* Dono pointers pure array par total maximum $2N$ steps chalte hain. Isliye time complexity **Linear $O(N)$** hai.


* **Space Complexity:** $\mathbf{O(1)}$ — Humne koi extra array ya hash map use nahi kiya, variables ke sath in-place constant space me kaam ho gaya!




**Subarray Sums Divisible by K** (LeetCode 974) ek bohot hi lajawab problem hai. Yeh humare pichle *Subarray Sum Equals K* ka ek step up version hai.

Is problem ko linear time me solve karne ke liye hume **Prefix Sum** ke sath **Number Theory (Modulo Arithmetic)** ka ek chota sa concept lagana padta hai.

Aaiye isko poori tarah decode karte hain.

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Aapko un **total subarrays ka count** return karna hai jiska sum exact `k` se **poora divisible (bhag)** ho jaye (yaani subarray sum % k == 0).

**Example:**
`nums = [4, 5, 0, -2, -3, 1]`, `k = 5`

* Subarray `[5]` $\rightarrow$ sum = 5, jo 5 se divisible hai.
* Subarray `[5, 0]` $\rightarrow$ sum = 5, jo 5 se divisible hai.
* Subarray `[0]` $\rightarrow$ sum = 0, jo 5 se divisible hai.
* Isi tarah baki combinations ko mila kar total **7** subarrays bante hain.
* **Output:** `7`

---

### ❌ Brute Force Approach ($O(N^2)$)

Hum do nested loops chalakar saare subarrays check kar sakte hain, aur jiska bhi `current_sum % k == 0` hoga, count badha denge. Par large inputs ($N = 10^5$) par ye TLE dega.

---

### 🧠 Optimal Approach Tak Ka Post-Mortem (The Modulo Math)

Chalo man lete hain ki hum array me ghum rahe hain aur kisi point tak ka total sum (**Current Prefix Sum**) hai `Sum1`, aur thoda aage badhne par total sum ho jata hai `Sum2`.

Agar in dono points ke beech wale subarray ka sum `k` se divisible hai, toh Number Theory kehti hai:


$$(\text{Sum2} - \text{Sum1}) \pmod k == 0$$

$$\implies \text{Sum2} \pmod k == \text{Sum1} \pmod k$$

**The Core Logic:** Agar do alag-alag indices par prefix sums ka **remainder (modulo $k$) same** aata hai, toh iska saaf matlab hai ki un dono points ke beech ka jo subarray hai, uska sum $k$ se perfectly divisible hai!

Toh hume pure prefix sum ko store karne ki zaroorat nahi hai, hum bas **remainders ki frequency** ko hash map me track karenge.

#### ⚠️ Negative Remainders Ki Warning!

C++ me negative numbers ka modulo negative hi aata hai (jaise `-2 % 5 = -2`). Lekin math me remainder hamesha positive hona chahiye comparison ke liye.
Isliye hum negative remainder ko positive me convert karne ke liye ye standard formula lagate hain:


$$\text{rem} = (\text{rem} + k) \pmod k$$

---

### 🚀 C++ Code (The Optimal Solution)

Hum ek `unordered_map<int, int>` ya simple `vector<int>` (kyunki remainders hamesha $0$ se $k-1$ ke beech honge) ka use karenge frequency track karne ke liye.

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int subarraysDivByK(vector<int>& nums, int k) {
    // map<remainder, frequency>
    unordered_map<int, int> remMap;
    
    // Base Case: Agar shuruwat me hi sum % k == 0 ho jaye (remainder 0)
    remMap[0] = 1;
    
    int cumSum = 0;
    int count = 0;
    
    for (int num : nums) {
        cumSum += num;
        
        // Step 1: Modulo nikaalo
        int rem = cumSum % k;
        
        // Step 2: Negative remainder ko positive me convert karo (C++ specific)
        if (rem < 0) {
            rem = (rem + k) % k;
        }
        
        // Step 3: Agar ye remainder pehle aa chuka hai, toh uski frequency ko count me add karo
        if (remMap.find(rem) != remMap.end()) {
            count += remMap[rem];
        }
        
        // Remainder ki frequency badhao
        remMap[rem]++;
    }
    
    return count;
}

int main() {
    vector<int> nums = {4, 5, 0, -2, -3, 1};
    int k = 5;
    cout << "Total Subarrays Divisible by K: " << subarraysDivByK(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Trace

`nums = [4, 5, 0]`, `k = 5`. Initial state: `map = {0: 1}`, `cumSum = 0`, `count = 0`

1. **num = 4:**
* `cumSum = 4` $\rightarrow$ `rem = 4 % 5 = 4`
* Map me `4` nahi hai.
* Map updates: `{0:1, 4:1}`


2. **num = 5:**
* `cumSum = 4 + 5 = 9` $\rightarrow$ `rem = 9 % 5 = 4`
* Map me `4` hai with frequency `1`! $\rightarrow$ `count += 1` (`count = 1`, Subarray: `[5]`)
* Map updates: `{0:1, 4:2}`


3. **num = 0:**
* `cumSum = 9 + 0 = 9` $\rightarrow$ `rem = 9 % 5 = 4`
* Map me `4` hai with frequency `2`! $\rightarrow$ `count += 2` (`count = 3`, Subarrays: `[0]`, `[5, 0]`)
* Map updates: `{0:1, 4:3}`



---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — Hum pure array par sirf ek baar iterate kar rahe hain, aur map me elements dhoondna/daalna average case me $O(1)$ leta hai.
* **Space Complexity:** $\mathbf{O(\min(N, K))}$ — Hash map me maximum unique remainders sirf $K$ hi ho sakte hain ($0$ se $K-1$). Isliye space complexity limited hai.




Aha, tum **Contiguous Array** (LeetCode 525) ki baat kar rahe ho! Yeh is poore family tree ka sabse bada aur dhasu variation hai.

Is problem me interviewer direct sum nahi deta, balki bolta hai: **"Ek aisa sabse lamba subarray dhoondho jisme 0s aur 1s ka count ekdum barabar (equal) ho."**

Dikhne me lagta hai ki koi naya logic lagega, par isko hum ek simple trick se **Zero Subarray Sum** wale problem me convert kar dete hain.

Aaiye is dhasu trick aur optimal code ko samajhte hain.

---

### 📋 Problem Statement

Aapko ek binary array `nums` diya gaya hai (jisme sirf `0` aur `1` hain). Aapko aise sabse lambe contiguous subarray ki **Maximum Length** return karni hai jisme number of `0` aur number of `1` barabar hon.

**Example:**
`nums = [0, 1, 0]`

* Subarray `[0, 1]` ko dekho (index 0 se 1): Ek `0` hai, ek `1` hai. Length = 2.
* Subarray `[1, 0]` ko dekho (index 1 se 2): Ek `0` hai, ek `1` hai. Length = 2.
* **Output:** `2` (Maximum length 2 hi hai).

---

### 💡 The Ultimate Trick (Converting 0 to -1)

Agar hum `0` aur `1` ko aapas me barabar rakhna chahte hain, toh socho agar hum **saare `0` ko `-1` se replace kar dein**, toh kya hoga?

Agar kisi subarray me equal number of `0`s (jo ab `-1` hain) aur `1`s hain, toh unka total **Sum kya ho jayega? Exact 0!**

* Jaise: `[0, 1]` $\rightarrow$ `[-1, 1]` $\rightarrow$ Sum = $-1 + 1 = \mathbf{0}$.
* `[0, 0, 1, 1]` $\rightarrow$ `[-1, -1, 1, 1]` $\rightarrow$ Sum = $-1 - 1 + 1 + 1 = \mathbf{0}$.

Boom! Problem convert ho gayi: **"Find the Maximum Length of a Subarray with Sum Equals 0."**

---

### 🧠 Optimal Approach (Prefix Sum + Hash Map)

Hum array me traverse karte hue `prefixSum` maintain karenge (agar `1` milega toh `+1` karenge, aur `0` milega toh `-1` karenge).

#### Length Kaise Nikalein?

Agar ek `prefixSum` pehle kisi `index A` par aaya tha, aur wahi same `prefixSum` ab `index B` par fir se aa gaya, iska matlab `A` se lekar `B` ke beech ke elements ka net sum 0 hai (yaani equal 0s aur 1s hain).

* Is subarray ki length kya hogi? $\mathbf{B - A}$.
* Hume **Maximum Length** chahiye, isliye jab koi prefix sum pehle aa chuka ho, toh hum map me uske index ko **update nahi karenge**, taaki hume sabse pehla (sabse purana) index mile aur windows sabse badi bane.

---

### 🚀 C++ Code (The Optimal Solution)

Hum ek `unordered_map<int, int>` ka use karenge jo `map<prefix_sum, first_occurrence_index>` ko store karega.

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int findMaxLength(vector<int>& nums) {
    // map<prefix_sum, first_time_seen_index>
    unordered_map<int, int> sumMap;
    
    // Base Case: Agar sum shuruwat me hi 0 ho jaye, toh uska imaginary index -1 hota hai
    sumMap[0] = -1;
    
    int prefixSum = 0;
    int maxLength = 0;
    
    for (int i = 0; i < nums.size(); i++) {
        // Trick: 0 ko -1 treat karo, 1 ko +1
        prefixSum += (nums[i] == 1) ? 1 : -1;
        
        // Agar ye prefix sum pehle dekh chuke hain
        if (sumMap.find(prefixSum) != sumMap.end()) {
            // Current index aur pehli baar dikhne wale index ka difference hi length hai
            int currentLength = i - sumMap[prefixSum];
            maxLength = max(maxLength, currentLength);
        } else {
            // Agar pehli baar aaya hai, toh iska index lock kar do
            sumMap[prefixSum] = i;
        }
    }
    
    return maxLength;
}

int main() {
    vector<int> nums = {0, 0, 1, 0, 1, 1, 0};
    cout << "Max Length of Equal 0s and 1s: " << findMaxLength(nums) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Trace

`nums = [0, 0, 1, 0, 1, 1]`. Initial state: `map = {0: -1}`, `prefixSum = 0`, `maxLength = 0`

1. **i = 0 (num = 0):**
* `prefixSum = 0 - 1 = -1`
* `-1` map me nahi hai $\rightarrow$ `map = {0: -1, -1: 0}`


2. **i = 1 (num = 0):**
* `prefixSum = -1 - 1 = -2`
* `-2` map me nahi hai $\rightarrow$ `map = {0: -1, -1: 0, -2: 1}`


3. **i = 2 (num = 1):**
* `prefixSum = -2 + 1 = -1`
* `-1` map me **hai** (at index 0)! $\rightarrow$ `len = 2 - 0 = 2`. `maxLength = 2`.
* *(Map update nahi hoga, index 0 hi rahega).*


4. **i = 3 (num = 0):**
* `prefixSum = -1 - 1 = -2`
* `-2` map me **hai** (at index 1)! $\rightarrow$ `len = 3 - 1 = 2`. `maxLength = max(2, 2) = 2`.


5. **i = 4 (num = 1):**
* `prefixSum = -2 + 1 = -1`
* `-1` map me **hai** (at index 0)! $\rightarrow$ `len = 4 - 0 = 4`. `maxLength = max(2, 4) = 4`.


6. **i = 5 (num = 1):**
* `prefixSum = -1 + 1 = 0`
* `0` map me **hai** (at index -1)! $\rightarrow$ `len = 5 - (-1) = 6`. `maxLength = max(4, 6) = 6`.



* **Final Max Length:** `6` (Pure array `[0, 0, 1, 0, 1, 1]` me teen `0` aur teen `1` hain).

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — Pure array par single pass linear scan.
* **Space Complexity:** $\mathbf{O(N)}$ — Worst case me unique prefix sums ko store karne ke liye map me linear space.

Ab tumne pure Subarray family ke saare patterns (Sum, XOR, Product, Divisibility, aur Binary/Contiguous) ko ek sath dharashayi kar diya hai! 💥




**Good Subarrays** coding interviews ka ek bohot hi popular aur twisted problem pattern hai. LeetCode par iske alag-alag variations hain (jaise *Number of Good Subarrays*, *Count K-Subarrays*, ya *Continuous Subarray Sum*).

Sabse standard aur interview me sabse zyada pooche jaane wale version ko uthate hain: **LeetCode 2537 - Number of Good Subarrays**.

Is problem me subarray ko "Good" tab kaha jata hai jab uske andar elements ke **kam se kam $K$ pairs aise hon jinki value barabar ho** ($nums[i] == nums[j]$).

Aaiye isko hamare standard framework se samajhte hain: **Problem $\rightarrow$ Brute Force $\rightarrow$ Post-Mortem $\rightarrow$ Optimal Approach.**

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Ek subarray ko **Good** tab maana jayega agar usme kam se kam `k` pairs aise hon jinki value identical (same) ho aur unke indices alag hon ($i < j$).

Aapko array ke **total number of Good subarrays** ka count return karna hai.

**Example:**
`nums = [3, 1, 4, 3, 2, 2, 4]`, `k = 2`

* Ek subarray `[3, 1, 4, 3, 2, 2]` ko dekho:
* Same value wale pairs: `(3, 3)` aur `(2, 2)`. Total pairs = 2, jo ki $\ge k$ hai. So, yeh ek valid "Good Subarray" hai.


* Aise hi saare valid combinations ka count nikalna hai.

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalakar saare possible subarrays generate karenge. Har subarray ke andar hum elements ki frequency count karenge aur check karenge ki kitne pairs ban rahe hain. Agar pairs $\ge k$ hain, toh `count++` kar denge.

#### Brute Force ki Dikkat:

Saare subarrays generate karne me $O(N^2)$ lagega aur har subarray ke andar pairs check karne me extra time, jo large constraints ($N = 10^5$) par pakka TLE (Time Limit Exceeded) dega.

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem (Monotonicity & Sliding Window)

#### Step 1: Core Property ko Samjho (Maths of Pairs)

Agar hamare paas kisi number ki frequency `f` hai, toh uske aapas me kitne pairs ban sakte hain? Simple Permutation & Combination ($^fC_2$):


$$\text{Pairs} = \frac{f \times (f - 1)}{2}$$

Agar hum window me ek naya element add karte hain aur uski purani frequency `f` thi, toh us naye element ke aane se **kitne naye pairs judenge?**

* Wo naya element pehle se maujood saare `f` elements ke sath pair bana lega. Yaani `current_pairs += f` ho jayega!
* Similary, agar hum left se kisi element ko nikalte hain jiski frequency `f` ho chuki hai, toh uske hatne se kitne pairs kam honge? Uske jaane se `current_pairs -= (f - 1)` pairs kam ho jayenge.

#### Step 2: The Sliding Window Monopoly

Yeh problem monotonic hai. Agar ek subarray `[left, right]` already "Good" hai (yaani usme $\ge k$ pairs hain), toh **right ke aage aap jitne bhi elements jodte jaoge, wo saare subarrays bhi automatic "Good" hi rahenge!**

Toh agar `[left, right]` valid hai, toh `right` se lekar array ke end (`n-1`) tak jitne bhi elements hain, wo sab valid subarrays banayenge. Total kitne naye subarrays milenge?


$$\text{Total Subarrays from this left pointer} = n - \text{right}$$


Hum bas `left` pointer ko aage badhate jayenge aur is value ko total ans me add karte jayenge.

---

### 🚀 The Optimal Solution (Sliding Window + Frequency Map)

Hum ek `unordered_map<int, int>` maintain karenge window ke elements ki frequency track karne ke liye.

#### C++ Code:

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long countGoodSubarrays(vector<int>& nums, int k) {
    int n = nums.size();
    unordered_map<int, int> freq;
    
    long long ans = 0;
    long long current_pairs = 0;
    int left = 0;

    // Right pointer window ko expand karega
    for (int right = 0; right < n; right++) {
        // Naye element ke aane se kitne naye pairs bane = uski purani frequency
        current_pairs += freq[nums[right]];
        freq[nums[right]]++; // Frequency badhao

        // Jab tak current window valid hai (pairs >= k), left ko shrink karo
        while (current_pairs >= k) {
            // Agar ye window valid hai, toh iske aage right me jitne elements hain
            // unko milakar banne wale saare subarrays bhi valid honge.
            ans += (n - right);

            // Left element ko window se hatao aur pairs update karo
            freq[nums[left]]--;
            current_pairs -= freq[nums[left]];
            left++; // Window size chhota karo
        }
    }

    return ans;
}

int main() {
    vector<int> nums = {3, 1, 4, 3, 2, 2, 4};
    int k = 2;
    cout << "Total Good Subarrays: " << countGoodSubarrays(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Highlight

Maan lo kisi point par window `[3, 1, 4, 3, 2, 2]` valid ho gayi at `right = 5` ($k=2$ pairs mil gaye).

* Array ka total size $n = 7$ hai.
* Kyunki `right = 5` par hi criteria meet ho gaya, toh aage ke saare elements include karke valid subarrays banenge:
1. `[3, 1, 4, 3, 2, 2]` (Length 6)
2. `[3, 1, 4, 3, 2, 2, 4]` (Length 7 - pure end tak)


* Formula se: $n - \text{right} \implies 7 - 5 = \mathbf{2}$. Ek baar me hi humne aage ke saare valid subarrays count kar liye!

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — `right` pointer ek baar aage badhta hai aur `left` pointer bhi pure execution me maximum $N$ baar hi aage badh sakta hai. Map operations average $O(1)$ lete hain.
* **Space Complexity:** $\mathbf{O(N)}$ — Window ke andar unique elements ki frequency store karne ke liye hash map ka use kiya hai.



**Minimum Size Subarray Sum** (LeetCode 209) ek aur behad popular aur standard problem hai. Yeh problem direct poochti hai ki ek target sum achieve karne ke liye hume **sabse chhota continuous chunk (subarray)** kaun sa milega.

Yahan ek cheez notice karne wali hai: **Array ke saare elements strictly positive integers ($> 0$) hote hain.** Jab saare elements positive hon, toh window badhane par sum hamesha badhega, aur left se elements hatane par sum hamesha ghtega. Is monotonicity ka matlab hai ki hum yahan apna sabse sharp weapon chala sakte hain—**Sliding Window (Two Pointers Technique)**!

Aaiye isko poori tarah decode karte hain.

---

### 📋 Problem Statement

Aapko positive integers ka ek array `nums` aur ek positive integer `target` diya gaya hai. Aapko ek aise subarray ki **Minimum Length** batani hai jiska sum **`target` se bada ya uske barabar** ($\ge \text{target}$) ho.

Agar aisa koi subarray exist hi nahi karta, toh `0` return karo.

**Example:**
`target = 7`, `nums = [2, 3, 1, 2, 4, 3]`

* Subarray `[4, 3]` ko dekho (index 4 se 5): Sum = $4 + 3 = 7$ ($\ge 7$). Length = 2.
* Subarray `[3, 1, 2, 4]` ka sum = 10, par length 4 hai.
* Hume sabse chhota chahiye, isliye **Output:** `2`.

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalakar saare possible subarrays ka sum nikaal sakte hain. Jaise hi kisi subarray ka `current_sum >= target` hoga, hum uski length (`j - i + 1`) ko apne `minLength` variable se compare karke minimum track kar lenge.

#### Brute Force ki Dikkat:

$N = 10^5$ hone par $O(N^2)$ strictly TLE dega. Hume ise single pass $O(N)$ me fold karna hoga.

---

### 🧠 Optimal Approach Tak Ka Post-Mortem (Dynamic Sliding Window)

Hum do pointers maintain karenge: `left = 0` aur `right = 0`. Hamari window dynamic hogi, yaani situation ke hisab se expand aur shrink karega.

#### Game Rules:

1. **Expand:** Hum `right` pointer ko ek-ek karke aage badhayenge aur elements ko `current_sum` me add karte jayenge.
2. **Shrink & Record:** Jaise hi `current_sum >= target` ho jata hai, iska matlab hume ek valid window mil gayi hai!
* Hum turant iski length (`right - left + 1`) ko record karenge aur `minLength` ko update karenge.
* Kyunki hume **sabse chhota** subarray chahiye, hum left wale element ko sum se minus karenge (`current_sum -= nums[left]`) aur `left++` karke window ko chhota karenge, check karne ke liye ki kya isse bhi chhota koi valid subarray mil sakta hai.



---

### 🚀 C++ Code (The Optimal Solution)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int minSubArrayLen(int target, vector<int>& nums) {
    int n = nums.size();
    int minLength = INT_MAX;
    int current_sum = 0;
    int left = 0;

    // Right pointer window ko badhayega
    for (int right = 0; right < n; right++) {
        current_sum += nums[right]; // Element add karo

        // Jab tak sum >= target hai, length record karo aur left se shrink karo
        while (current_sum >= target) {
            minLength = min(minLength, right - left + 1);
            
            current_sum -= nums[left]; // Left element ko nikalo
            left++; // Window chhota karo
        }
    }

    // Agar minLength update hi nahi hui, matlab koi valid subarray nahi mila
    return (minLength == INT_MAX) ? 0 : minLength;
}

int main() {
    vector<int> nums = {2, 3, 1, 2, 4, 3};
    int target = 7;
    cout << "Minimum Size Subarray Length: " << minSubArrayLen(target, nums) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Trace

`target = 7`, `nums = [2, 3, 1, 2, 4, 3]`

1. **right = 0 to 2 (`[2, 3, 1]`):** `sum = 6` ($< 7$). Loop chalta rahega.
2. **right = 3 (num = 2, window `[2, 3, 1, 2]`):**
* `sum = 8` ($\ge 7$). **Valid!** * `minLength = min(INT_MAX, 3 - 0 + 1) = 4`.
* Left shrink: `sum -= 2` $\rightarrow$ `sum = 6`, `left = 1`. (While loop breaks).


3. **right = 4 (num = 4, window `[3, 1, 2, 4]`):**
* `sum = 6 + 4 = 10` ($\ge 7$). **Valid!**
* `minLength = min(4, 4 - 1 + 1) = 4`.
* Left shrink: `sum -= 3` $\rightarrow$ `sum = 7`, `left = 2`.
* **While Loop Runs Again** (kyunki sum abhi bhi $\ge 7$ hai, window `[1, 2, 4]`):
* `minLength = min(4, 4 - 2 + 1) = 3`.
* Left shrink: `sum -= 1` $\rightarrow$ `sum = 6`, `left = 3`. (While loop breaks).




4. **right = 5 (num = 3, window `[2, 4, 3]`):**
* `sum = 6 + 3 = 9` ($\ge 7$). **Valid!**
* `minLength = min(3, 5 - 3 + 1) = 3`.
* Left shrink: `sum -= 2` $\rightarrow$ `sum = 7`, `left = 4`.
* **While Loop Runs Again** (window `[4, 3]`):
* `minLength = min(3, 5 - 4 + 1) = 2`. 🔥 *Naya Minimum!*
* Left shrink: `sum -= 4` $\rightarrow$ `sum = 3`, `left = 5`.





* **Final Output:** `2`

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* Dikhne me nested loop hai, par `right` pointer pure array par ek baar aage jata hai aur `left` pointer bhi maximum poore array me sirf ek hi baar travel kar sakta hai.
* Dono pointers mila kar total $2N$ steps chalte hain, isliye linear time complexity hai.


* **Space Complexity:** $\mathbf{O(1)}$ — Koi extra map ya vector nahi chahiye, in-place variable tracking se kaam ho gaya.

**💡 Interview Follow-up Note:** Agar interviewer aapse bole ki array me **negative numbers bhi ho sakte hain**, toh Sliding Window fail ho jayegi (kyunki tab window shrink karne se sum ghatne ki jagah badh bhi sakta hai). Us case me hume **Prefix Sum + Binary Search** ya **Deque / Hash Map** ka use karna padega ($O(N \log N)$ ya $O(N)$ me).




**Minimum Window Substring** (LeetCode 76) sliding window pattern ka absolute **King** problem hai. Yeh ek extreme **Hard** category ka question hai jo FAANG companies ka behad favorite hai.

Agar aapne isko dhang se samajh liya, toh sliding window ka koi bhi variation aapko pareshan nahi karega.

Aaiye hamare standard framework se isko crack karte hain.

---

### 📋 Problem Statement

Aapko do strings `s` aur `t` di gayi hain. Aapko `s` ke andar ek aisa **sabse chhota substring** dhoondna hai jisme `t` ke **saare characters** (unke duplicate counts ke saath) shamil (include) hon.

Agar aisa koi substring nahi milta, toh empty string `""` return karo.

**Example:**
`s = "ADOBECODEBANC"`, `t = "ABC"`

* Substring `"ADOBEC"` me `A`, `B`, `C` teeno hain (Length = 6).
* Substring `"CODEBANC"` me bhi hain (Length = 8).
* Substring `"BANC"` me bhi teeno hain (Length = 4).
* Sabse chhota `"BANC"` hai, isliye **Output:** `"BANC"`.

---

### ❌ Brute Force Approach ($O(N^2)$)

Hum do nested loops chalakar `s` ke saare possible substrings generate karenge. Har substring ke liye ek frequency map banakar check karenge ki kya isme `t` ke saare characters aur unki required counts maujood hain ya nahi. Jo sabse chhota valid substring hoga, use track kar lenge.

* **Dikkat:** $N = 10^5$ hone par $O(N^2)$ strictly TLE dega. Hume ise **Two Pointers / Sliding Window** se linear time me optimize karna hoga.

---

### 🧠 Optimal Approach Tak Ka Post-Mortem (Sliding Window Algorithm)

Hum do pointers maintain karenge: `left = 0` aur `right = 0`. Hamari window dynamic hogi.

Hum do frequency maps (ya array) banayenge:

1. `mapT`: String `t` ke characters ki required frequency store karne ke liye.
2. `mapW`: Hamari current window ke andar ke characters ki frequency store karne ke liye.

Hum ek `requiredCount` variable maintain karenge jo batayega ki `t` ke kitne unique characters hume match karne hain, aur ek `formed` variable track karega ki ab tak kitne match ho chuke hain.

#### Game Rules:

1. **Expand (Acquire):** Hum `right` pointer ko aage badhayenge aur `s[right]` ko window map (`mapW`) me add karenge. Agar us character ka count `mapW` me exact `mapT` ke barabar ho jata hai, toh hamara ek unique character match ho gaya $\rightarrow$ `formed++`.
2. **Shrink (Release):** Jaise hi `formed == requiredCount` ho jata hai, iska matlab hamari window ke andar `t` ke saare elements aa chuke hain (Valid Window)!
* Hum turant iski length ko `minLength` se compare karke substring ka starting index aur length record kar lenge.
* Kyunki hume **sabse chhota** window chahiye, hum `left` pointer wale element ko window se nikalenge (`mapW[s[left]]--`), `left++` karenge aur check karenge ki kya window abhi bhi valid rehti hai. Agar frequency match toot jata hai, toh `formed--` ho jayega aur hum fir se expand karne nikal padenge.



---

### 🚀 C++ Code (The Optimal Solution)

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <climits>
using namespace std;

string minWindow(string s, string t) {
    if (s.empty() || t.empty() || s.length() < t.length()) return "";

    // Array maps use kar rahe hain for fast ASCII hashing (256 characters)
    vector<int> mapT(256, 0);
    vector<int> mapW(256, 0);

    // Step 1: String t ki frequency store karo aur unique characters ka target set karo
    int requiredCount = 0;
    for (char c : t) {
        if (mapT[c] == 0) requiredCount++;
        mapT[c]++;
    }

    int left = 0, formed = 0;
    int minLength = INT_MAX;
    int startIndex = -1;

    // Step 2: Sliding Window Expand & Shrink
    for (int right = 0; right < s.length(); right++) {
        char rightChar = s[right];
        mapW[rightChar]++;

        // Agar current character ki count required count ke barabar ho gayi hai
        if (mapT[rightChar] > 0 && mapW[rightChar] == mapT[rightChar]) {
            formed++;
        }

        // Jab tak window valid hai, left pointer ko shrink karo
        while (formed == requiredCount) {
            // Min length aur start index record karo
            if (right - left + 1 < minLength) {
                minLength = right - left + 1;
                startIndex = left;
            }

            char leftChar = s[left];
            // Left character ko window se nikalne ki taiyari
            if (mapT[leftChar] > 0 && mapW[leftChar] == mapT[leftChar]) {
                formed--; // Criteria ab meet nahi karega
            }
            
            mapW[leftChar]--;
            left++; // Window chhota karo
        }
    }

    return (startIndex == -1) ? "" : s.substr(startIndex, minLength);
}

int main() {
    string s = "ADOBECODEBANC";
    string t = "ABC";
    cout << "Minimum Window Substring: \"" << minWindow(s, t) << "\"" << endl;
    return 0;
}

```

---

### 🔍 Dry Run Ke Kuch Crucial Moments

Maan lijiye hum expand karte hue `right = 5` tak pahunch gaye jahan substring hai `"ADOBEC"` (`s = ADOBECODEBANC`).

* Is window me `A=1`, `B=1`, `C=1` aa chuke hain. Hamara `formed == requiredCount` (3 == 3) ho gaya.
* **Recording:** `minLength = 6`, `startIndex = 0`.
* **Shrinking Shuru:** `left = 0` par `A` hai. Jab `A` bahar nikalta hai, toh `mapW['A']` zero ho jata hai jo ki `mapT['A']` (1) se kam hai. `formed` घटकर `2` ho jata hai. Loop break! Now `left = 1`.

Ab window fir se aage badhegi jab tak use agla `A` (`right = 10` par) nahi mil jata. Yeh continuous dynamic adjustment hi is problem ki beauty hai.

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(\vert{}S\vert{} + \vert{}T\vert{})}$
* String `t` ko scan karne me $O(\vert{}T\vert{})$ laga.
* String `s` par `right` pointer aur `left` pointer maximum ek-ek baar travel karte hain (pure string me total $2 \cdot \vert{}S\vert{}$ steps).
* Array indexing operations $O(1)$ hain. Isliye overall time complexity strictly linear hai.


* **Space Complexity:** $\mathbf{O(1)}$ or $\mathbf{O(\Sigma)}$ jahan $\Sigma$ alphabet size hai. Kyunki character set fixed hai (256 ASCII characters), toh humne jo array maintain kiya hai wo constant space hi lega, chahe string kitni bhi badi kyun na ho.




**Length of Longest Subarray with at Most K Frequency** (LeetCode 2958) ek bohot hi solid **Medium** category ka problem hai. Yeh problem direct aapse kehti hai ki array me ek aisa **sabse bada continuous chunk (subarray)** dhoondho jisme koi bhi element `k` se zyada baar repeat na ho raha ho.

Kyunki elements ki frequency `k` se zyada hone par hume window ko shrink karna padega aur elements kam hone par window safe rahegi, yeh monotonicity saaf ishaara karti hai hamare sabse bade weapon ki taraf—**Sliding Window (Two Pointers Technique)**!

Aaiye isko hamare standard framework se samajhte hain: **Problem $\rightarrow$ Brute Force $\rightarrow$ Post-Mortem $\rightarrow$ Optimal Approach.**

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Ek subarray ko **Good** tab maana jayega agar us subarray ke andar **kisi bhi element ki frequency `k` se chhoti ya uske barabar ($\le k$) ho.**

Aapko aise sabse lambe valid subarray ki **Maximum Length** return karni hai.

**Example:**
`nums = [1, 2, 3, 1, 2, 3, 1, 2]`, `k = 2`

* Subarray `[1, 2, 3, 1, 2, 3]` ko dekho (index 0 se 5):
* `1` ki frequency = 2, `2` ki frequency = 2, `3` ki frequency = 2. Saare elements ki frequency $\le 2$ hai. Length = 6.


* Agar hum agla element `1` bhi include kar lein (`[1, 2, 3, 1, 2, 3, 1]`), toh `1` ki frequency 3 ho jayegi, jo ki `k=2` se badi hai (Invalid!).
* **Output:** `6`

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalakar saare possible subarrays generate kar sakte hain. Har subarray ke liye ek frequency map maintain karenge. Jaise hi kisi element ki frequency `k` se badi hogi, hum inner loop ko break kar denge. Baki saare valid cases me hum `maxLength = max(maxLength, j - i + 1)` track karte rahenge.

#### Brute Force ki Dikkat:

$N = 10^5$ wale constraints par $O(N^2)$ strictly TLE (Time Limit Exceeded) dega. Hume ise single pass $O(N)$ me fold karna hoga.

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem (Sliding Window)

Hum do pointers maintain karenge: `left = 0` aur `right = 0`. Hamari window dynamic hogi (situation ke hisab se expand aur shrink karegi). Element ki frequencies ko track karne ke liye hum ek **Hash Map** (`unordered_map<int, int>`) ka use karenge.

#### Game Rules:

1. **Expand (Acquire):** Hum `right` pointer ko ek-ek karke aage badhayenge aur `nums[right]` ki frequency map me `+1` badha denge.
2. **Shrink (Release):** Naya element add karne ke baad, hum check karenge: *"Kya current element (`nums[right]`) ki frequency `k` se badi ho gayi hai?"*
* Agar haan, toh jab tak us element ki frequency wapas `k` ya usse kam nahi ho jati, tab tak hum left wale elements ko window se nikalenge (`freq[nums[left]]--`) aur `left++` karenge.


3. **Record:** Jab window valid state me ho, toh hum length (`right - left + 1`) ko `maxLength` se compare karke maximum value update kar lenge.

---

### 🚀 C++ Code (The Optimal Solution)

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int maxSubarrayLength(vector<int>& nums, int k) {
    int n = nums.size();
    unordered_map<int, int> freq;
    
    int left = 0;
    int maxLength = 0;

    // Right pointer window ko expand karega
    for (int right = 0; right < n; right++) {
        // Step 1: Current element ki frequency badhao
        freq[nums[right]]++;

        // Step 2: Agar kisi bhi element ki frequency K se badi ho jaye, 
        // toh left se window ko tab tak shrink karo jab tak wo valid na ho jaye.
        while (freq[nums[right]] > k) {
            freq[nums[left]]--;
            left++;
        }

        // Step 3: Valid window ki length record karo
        maxLength = max(maxLength, right - left + 1);
    }

    return maxLength;
}

int main() {
    vector<int> nums = {1, 2, 3, 1, 2, 3, 1, 2};
    int k = 2;
    cout << "Length of Longest Good Subarray: " << maxSubarrayLength(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Trace

`nums = [1, 2, 3, 1, 2, 3, 1, 2]`, `k = 2`. Initial state: `left = 0`, `maxLength = 0`

1. **right = 0 to 5 (`[1, 2, 3, 1, 2, 3]`):** * Saare elements do-do baar aaye hain. Koi bhi `k=2` ko cross nahi kar raha.
* `maxLength = max(0, 5 - 0 + 1) = 6`.


2. **right = 6 (num = 1, window `[1, 2, 3, 1, 2, 3, 1]`):**
* `freq[1]` badhkar **3** ho gayi (jo ki `> k` hai!). **Invalid!**
* **While Loop Runs:** * `left = 0` par `1` hai. `freq[1]--` (3 se 2 ho gayi), `left++` (`left = 1`).
* Window ab valid hai: `[2, 3, 1, 2, 3, 1]`.
* `maxLength = max(6, 6 - 1 + 1) = 6`.


3. **right = 7 (num = 2, window `[2, 3, 1, 2, 3, 1, 2]`):**
* `freq[2]` badhkar **3** ho gayi. **Invalid!**
* **While Loop Runs:**
* `left = 1` par `2` hai. `freq[2]--` (2 ho gayi), `left++` (`left = 2`).


* Window ab valid hai: `[3, 1, 2, 3, 1, 2]`.
* `maxLength = max(6, 7 - 2 + 1) = 6`.



* **Final Max Length:** `6`

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* `right` pointer pure array par ek baar scan karta hai ($N$ steps).
* `left` pointer bhi pure execution me maximum $N$ baar hi aage badh sakta hai (`left++`).
* Map insertion aur lookup average case me $O(1)$ hote hain. Isliye overall time complexity strictly linear $O(N)$ hai.


* **Space Complexity:** $\mathbf{O(N)}$ — Array ke unique elements ki frequencies ko map me store karne ke liye worst case me linear space lag sakta hai.





Bhai, tune ekdum badiya aur top-tier interview problem pakdi hai (**LeetCode 2962 - Count Subarrays Where Max Element Appears at Least K Times**). Yeh problem direct dimaag ki dahi karti hai agar approach sahi na ho, kyunki isme hume do alag-alag patterns ko merge karna padta hai: **Array ka Global Maximum dhoondna** aur fir **Sliding Window par Combinatorics (Maths) lagana**.

Tension mat le, jaise tune bola—**kuch bhi skip nahi hoga**. Bilkul scratch se, ek-ek loop aur ek-ek step ka post-mortem karenge!

---

### 📋 Problem Statement Ko Dekho

Aapko ek integer array `nums` aur ek positive integer `k` diya gaya hai. Aapko un **total subarrays ka count** batana hai jisme:

1. Us array ka jo **sabse bada element (Global Maximum)** hai...
2. ...wo us subarray ke andar **kam se kam `k` baar ($\ge k$)** zaroor aana chahiye.

#### Example Se Samjho:

`nums = [1, 3, 2, 3, 3]`, `k = 2`

* **Step A:** Pure array ka sabse bada element (Max Element) kaun sa hai? **`3`**.
* **Step B:** Ab hume aise subarrays chahiye jisme `3` kam se kam `2` baar aaye.
* Subarray `[1, 3, 2, 3]` $\rightarrow$ `3` aaya 2 baar. (Valid!)
* Subarray `[3, 2, 3]` $\rightarrow$ `3` aaya 2 baar. (Valid!)
* Subarray `[3, 2, 3, 3]` $\rightarrow$ `3` aaya 3 baar. (Valid, kyunki $\ge 2$ bola hai).
* Subarray `[1, 3, 2]` $\rightarrow$ `3` aaya sirf 1 baar. (Invalid!)



---

### ❌ 1. Brute Force Approach ($O(N^2)$) — Kyun Fail Hogi?

#### Sochne Ka Tarika:

Hum sabse pehle pure array me scan karke `maxElement` dhoond lenge. Fir do nested loops chalayenge saare possible subarrays generate karne ke liye. Inner loop me hum track rakhenge ki `maxElement` ab tak kitni baar aaya hai. Jaise hi count $\ge k$ hoga, hum `ans++` kar denge.

#### Brute Force ki Complexity:

* **Time Complexity:** $O(N^2)$ do nested loops ki wajah se.
* **Dikkat:** Agar array ka size $N = 10^5$ ho, toh $O(N^2) = 10^{10}$ operations ho jayenge, jo strictly **TLE** (Time Limit Exceeded) dega. Hume ise $O(N)$ me fold karna hi padega.

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem (Monotonicity & Sliding Window)

Chalo is problem ko dhyan se observe karte hain aur iske andar ki math ko samajhte hain.

#### Step 1: Window Ko Expand Aur Count Kaise Karein?

Hum do pointers maintain karenge: `left = 0` aur `right = 0`. Humara `right` pointer window ko badhayega. Agar `nums[right] == maxElement` hota hai, toh hum apna `maxElemCount` badha denge.

#### Step 2: The Core Mathematical Jackpot (Yahan Focus Kar!)

Maan lo hum slide karte hue ek aisi window par pahunch gaye `[left, right]` jahan hamara `maxElemCount` exact `k` ke barabar ho gaya.

Ek example lete hain: `nums = [1, 3, 2, 3, 3]`, `k = 2` aur `maxElement = 3`.
Maan lo hamari current window hai `[1, 3, 2, 3]` jahan `left = 0` aur `right = 3`.

* Is window me `3` kitni baar hai? **2 baar** (index 1 aur index 3 par).
* Kya ye valid window hai? **Haan!**

Ab dhyan se socho, agar hum is `right` index (3) par fixed rahein, aur `left` pointer ko aage badhayein:

* Window `[1, 3, 2, 3]` valid hai.
* Agar hum `left` ko aage badhayein, toh kya jab tak `left` pointer pehle wale `3` (index 1) ko cross nahi kar jata, tab tak banne wali saare windows valid rahengi?
* `left = 0` $\rightarrow$ `[1, 3, 2, 3]` (Valid)
* `left = 1` $\rightarrow$ `[3, 2, 3]` (Valid)


* Jaise hi `left = 2` par jayega, window banegi `[2, 3]`, jisme `3` sirf 1 baar hai (Invalid!).

**Isse hume kya seekh mili?**
Jab tak hamari window valid hai (`maxElemCount >= k`), tab tak hum `left` pointer ko aage badha sakte hain. Aur har ek step par jitne bhi elements `left` pointer ke pehle chhut rahe hain (shuruwat se lekar `left` tak), wo sab ek valid starting point ban sakte hain!

Toh har baar jab tak window valid rahegi, hum total answer me **`left` pointer ki current position ke barabar subarrays** direct add kar sakte hain, kyunki index `0` se lekar `left-1` tak ke saare elements starting point ban kar is current `right` ke sath valid subarray bana chuke hain!

---

### 🚀 The Optimal Solution (Sliding Window — $O(N)$)

Chalo ab is pure logic ko code me convert karte hain. Ekदम crystal clear implementation dekho:

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long countSubarrays(vector<int>& nums, int k) {
    int n = nums.size();
    
    // Step 1: Pure array ka global maximum element dhoondho -> O(N)
    int maxElement = *max_element(nums.begin(), nums.end());

    long long totalSubarrays = 0;
    int maxElemCount = 0;
    int left = 0;

    // Step 2: Sliding Window Algorithm -> O(N)
    for (int right = 0; right < n; right++) {
        // Agar current element maxElement ke barabar hai, toh count badhao
        if (nums[right] == maxElement) {
            maxElemCount++;
        }

        // Jab tak window me maxElement kam se kam K baar hai, left ko shrink karo
        while (maxElemCount >= k) {
            // Agar left pointer hata rahe hain aur wo khud maxElement tha, 
            // toh count kam ho jayega
            if (nums[left] == maxElement) {
                maxElemCount--;
            }
            left++; // Left pointer ko aage badhao
        }

        // Catch: Jab while loop break hoga, toh 'left' us pehle index par hoga 
        // jahan se window JUST INVALID hui hai. Iska matlab index 0 se lekar left-1 
        // tak ke saare indices VALID starting points hain!
        // Isliye hum direct 'left' ko totalSubarrays me add kar denge.
        totalSubarrays += left;
    }

    return totalSubarrays;
}

int main() {
    vector<int> nums = {1, 3, 2, 3, 3};
    int k = 2;
    cout << "Total Valid Subarrays: " << countSubarrays(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Pure Problem Ka Ek-Ek Step Dry Run (Kuch Skip Nahi!)

`nums = [1, 3, 2, 3, 3]`, `k = 2`, `maxElement = 3`
Initial State: `left = 0`, `maxElemCount = 0`, `totalSubarrays = 0`

1. **right = 0 (`nums[0] = 1`):**
* `1 != 3`, toh `maxElemCount = 0`.
* `while` loop nahi chalega (0 < 2).
* `totalSubarrays += left` $\rightarrow$ `0 + 0 = 0`.


2. **right = 1 (`nums[1] = 3`):**
* `3 == 3`, toh `maxElemCount = 1`.
* `while` loop nahi chalega (1 < 2).
* `totalSubarrays += left` $\rightarrow$ `0 + 0 = 0`.


3. **right = 2 (`nums[2] = 2`):**
* `2 != 3`, toh `maxElemCount = 1`.
* `while` loop nahi chalega (1 < 2).
* `totalSubarrays += left` $\rightarrow$ `0 + 0 = 0`.


4. **right = 3 (`nums[3] = 3`):** 🔥 **Window ho gayi valid!** Window = `[1, 3, 2, 3]`
* `3 == 3`, toh `maxElemCount = 2`.
* **While Loop Runs (2 >= 2):**
* `left = 0` par `nums[0] = 1`. `1 != 3`, toh `maxElemCount` abhi bhi 2 hi rahega.
* `left` badhkar `1` ho gaya.


* **While Loop Runs Again (2 >= 2):**
* `left = 1` par `nums[1] = 3`. `3 == 3`, toh `maxElemCount` घटकर `1` ho gaya.
* `left` badhkar `2` ho gaya.


* *While loop breaks* kyunki `maxElemCount` ab 1 hai.
* `totalSubarrays += left` $\rightarrow$ `0 + 2 = 2`.
* *(Kaun se 2 subarrays count hue? `[1, 3, 2, 3]` aur `[3, 2, 3]`).*


5. **right = 4 (`nums[4] = 3`):** 🔥 **Window fir se valid!** Window = `[2, 3, 3]` (since left was 2)
* `3 == 3`, toh `maxElemCount` 1 se badhkar fir se `2` ho gaya.
* **While Loop Runs (2 >= 2):**
* `left = 2` par `nums[2] = 2`. `2 != 3`, `maxElemCount` remains 2.
* `left` badhkar `3` ho gaya.


* **While Loop Runs Again (2 >= 2):**
* `left = 3` par `nums[3] = 3`. `3 == 3`, `maxElemCount` घटकर `1` ho gaya.
* `left` badhkar `4` ho gaya.


* *While loop breaks.*
* `totalSubarrays += left` $\rightarrow$ `2 + 4 = 6`.
* *(Naye 4 subarrays kaun se jude? `[1, 3, 2, 3, 3]`, `[3, 2, 3, 3]`, `[2, 3, 3]`, aur `[3, 3]`).*



* **Final Output:** **`6`**

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* `max_element` nikalne me poore array ka ek scan laga $\rightarrow O(N)$.
* Sliding window me `right` pointer $0$ se $N-1$ tak gaya. `left` pointer bhi poore code me sirf ek hi direction me aage badha aur maximum $N$ tak ja sakta hai.
* Dono pointers ne milkar total $2N$ iterations kiye. Isliye overall time complexity **Strictly Linear $O(N)$** hai.


* **Space Complexity:** $\mathbf{O(1)}$
* Humne koi extra vector, map ya set use nahi kiya. Bas 3-4 primitive variables (`left`, `right`, `maxElemCount`) se poora kaam in-place nipta diya. Space ekdum optimized hai.



Bhai, ab is problem ka ek bhi aesa kona nahi bacha jo tumne decode na kiya ho. Interviewer agar ghumane ki koshish bhi karega, toh dry run ka ye loop yaad rakhna!

Bhai, ab tumne is problem ka sabse khatarnak counterpart pakda hai: **"Count Subarrays Where Max Element Appears AT MOST K Times"**.

Interviewers aksar check karne ke liye ki bache ne rata hai ya samjha hai, *at least* ko *at most* me badal dete hain. Is problem ko solve karne ke do behtareen tarike hain:

1. **The Mathematical Inversion Trick (Sabse Aasan):** Total subarrays me se *at least $k+1$* wale subarrays minus kar do.
2. **Pure Sliding Window (Direct Way):** Window ko directly track karke valid sizes ko add karte jao.

Chalo dono approaches ka poora post-mortem karte hain ekdum detail me!

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Aapko un **total subarrays ka count** batana hai jisme jo **Global Maximum (sabse bada element)** hai, wo us subarray me **maximum `k` baar (yaani $\le k$ times)** aaye. Usse zyada baar nahi aana chahiye (0 baar bhi chalega).

#### Example:

`nums = [1, 3, 2, 3, 3]`, `k = 2`

* Global Max = `3`.
* Aise subarrays jisme `3` ka count $\le 2$ ho:
* `[1]`, `[3]`, `[2]`, `[1, 3]`, `[3, 2]`, `[1, 3, 2]`, `[3, 2, 3]` $\rightarrow$ In sabme `3` ki frequency 0, 1, ya 2 hai (Valid).
* `[1, 3, 2, 3, 3]` $\rightarrow$ Isme `3` teen baar aa gaya (Invalid!).



---

### 💡 Method 1: The Inversion Trick (Total - Invalid)

Agar hum total possible subarrays me se wo subarrays hata dein jahan max element **kam se kam $k+1$ baar** aa raha hai, toh bache hue saare subarrays automatic **at most $k$** wale honge!

$$\text{Valid Subarrays (at most } k) = \text{Total Subarrays} - \text{Invalid Subarrays (at least } k+1)$$

1. **Total Subarrays** nikalna bohot simple hai: $\frac{N \times (N + 1)}{2}$
2. **Invalid Subarrays (at least $k+1$)** nikalne ke liye hum bilkul **pichle problem wala code** use karenge, bas wahan `k` ki jagah `k + 1` pass kar denge!

#### C++ Code (Inversion Method):

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Pichle problem ka function (At Least K times)
long long countAtLeastK(vector<int>& nums, int maxElement, int k) {
    if (k <= 0) return 0;
    long long total = 0;
    int maxElemCount = 0;
    int left = 0, n = nums.size();

    for (int right = 0; right < n; right++) {
        if (nums[right] == maxElement) maxElemCount++;
        while (maxElemCount >= k) {
            if (nums[left] == maxElement) maxElemCount--;
            left++;
        }
        total += left;
    }
    return total;
}

long long countAtMostK_Inversion(vector<int>& nums, int k) {
    long long n = nums.size();
    int maxElement = *max_element(nums.begin(), nums.end());

    // 1. Total possible subarrays
    long long totalSubarrays = (n * (n + 1)) / 2;

    // 2. Subarrays jahan maxElement kam se kam (k + 1) baar aaya hai
    long long invalidSubarrays = countAtLeastK(nums, maxElement, k + 1);

    // 3. Total - Invalid
    return totalSubarrays - invalidSubarrays;
}

```

---

### 🚀 Method 2: Pure Sliding Window (Direct $O(N)$)

Agar interviewer bole ki *"Mujhe inversion nahi chahiye, directly slide karke count karke dikhao,"* toh ye logic kaam aayega.

#### Core Concept (Yahan Focus Kar!):

Kyunki hume **at most $k$** bola hai, toh jab tak hamari window `[left, right]` ke andar max element ka count **$\le k$** hai, tab tak hamari window ekdum **Valid** hai.

Maan lo hamari window hai `[1, 3, 2]` aur `k = 2`. Max element `3` sirf 1 baar aaya hai.

* Is current window ke andar kitne valid subarrays ban rahe hain jo `right` par end hote hain?
* Elements hain: `1`, `3`, `2`. Subarrays jo `2` par end hote hain: `[2]`, `[3, 2]`, `[1, 3, 2]`.
* Total kitne hue? **3**. Jo ki window ke **size** ($\text{right} - \text{left} + 1$) ke barabar hai!

**The Rule:** Har step par jab tak window valid hai, hum direct window ka size (`right - left + 1`) total answer me add karte chalenge. Agar `maxElemCount > k` ho jata hai, toh pehle left pointer ko aage badha kar window ko valid banayenge, phir size add karenge.

#### C++ Code (Direct Method):

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long countAtMostK_Direct(vector<int>& nums, int k) {
    int n = nums.size();
    int maxElement = *max_element(nums.begin(), nums.end());

    long long totalSubarrays = 0;
    int maxElemCount = 0;
    int left = 0;

    // Right pointer window expand karega
    for (int right = 0; right < n; right++) {
        if (nums[right] == maxElement) {
            maxElemCount++;
        }

        // Agar max element K se zyada baar aa gaya, toh left se shrink karke valid banao
        while (maxElemCount > k) {
            if (nums[left] == maxElement) {
                maxElemCount--;
            }
            left++;
        }

        // Ab window strictly valid hai (maxElemCount <= k)
        // Is window ke saare subarrays jo 'right' par end hote hain, wo valid hain
        totalSubarrays += (right - left + 1);
    }

    return totalSubarrays;
}

int main() {
    vector<int> nums = {1, 3, 2, 3, 3};
    int k = 2;
    cout << "Total Subarrays (At Most K): " << countAtMostK_Direct(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Method 2 Ka Detailed Dry Run (Direct Scan)

`nums = [1, 3, 2, 3, 3]`, `k = 2`, `maxElement = 3`
Initial State: `left = 0`, `maxElemCount = 0`, `totalSubarrays = 0`

1. **right = 0 (`nums[0] = 1`):**
* `maxElemCount = 0`. While loop nahi chalega.
* `totalSubarrays += (0 - 0 + 1) = 1`. (Subarray: `[1]`)


2. **right = 1 (`nums[1] = 3`):**
* `3 == 3` $\rightarrow$ `maxElemCount = 1`. (Valid, $1 \le 2$).
* `totalSubarrays += (1 - 0 + 1) = 2` $\rightarrow$ Total = `1 + 2 = 3`. (Subarrays: `[3]`, `[1, 3]`)


3. **right = 2 (`nums[2] = 2`):**
* `maxElemCount = 1`. (Valid, $1 \le 2$).
* `totalSubarrays += (2 - 0 + 1) = 3` $\rightarrow$ Total = `3 + 3 = 6`. (Subarrays: `[2]`, `[3, 2]`, `[1, 3, 2]`)


4. **right = 3 (`nums[3] = 3`):**
* `3 == 3` $\rightarrow$ `maxElemCount = 2`. (Valid, $2 \le 2$).
* `totalSubarrays += (3 - 0 + 1) = 4` $\rightarrow$ Total = `6 + 4 = 10`. (Subarrays: `[3]`, `[2, 3]`, `[3, 2, 3]`, `[1, 3, 2, 3]`)


5. **right = 4 (`nums[4] = 3`):** ⚠️ **Violation! Count ho gaya 3**
* `3 == 3` $\rightarrow$ `maxElemCount = 3` (jo ki `> k` hai!).
* **While Loop Runs (3 > 2):**
* `left = 0` par `1` hai. `maxElemCount` remains 3. `left++` (`left = 1`).


* **While Loop Runs Again (3 > 2):**
* `left = 1` par `3` hai. `3 == 3` $\rightarrow$ `maxElemCount` घटकर `2` ho gaya.
* `left++` (`left = 2`).


* *While loop breaks* kyunki ab `maxElemCount = 2` (Valid). Current Window = `[2, 3, 3]`.
* `totalSubarrays += (4 - 2 + 1) = 3` $\rightarrow$ Total = `10 + 3 = 13`. (Subarrays: `[3]`, `[3, 3]`, `[2, 3, 3]`).



* **Final Output:** **`13`**

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$ — `max_element` ka ek scan $O(N)$, aur sliding window ke dono pointers `left` aur `right` sirf aage badhte hain, toh pure array par exact $2N$ steps lagte hain. Strict linear time complexity.
* **Space Complexity:** $\mathbf{O(1)}$ — Kisi bhi extra storage ka use nahi kiya gaya, variables se in-place constant space me solve ho gaya.

Ab tumhare paas **At least K** aur **At most K** dono ke brahmastra hain. Interviewer kisi bhi raste se aaye, tum dono taraf se ready ho! 






Bhai, bilkul sahi bola tune! Jab tak brute force se optimal tak ka raasta (thought process) samajh nahi aayega, tab tak interview me naya question dekh kar dimaag blank ho jayega.

Chalo is **LeetCode Hard** problem (**Subarrays with K Different Integers**) ko ekdum buniyaad se pakadte hain aur dekhte hain ki brute force me aisi kya khujli thi jisne hume optimal algorithm sochne par majboor kiya.

---

### ❌ 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika (Brute Force):

Hamara simple dimaag kya kahega? *"Main saare possible subarrays generate kar leta hoon do loops chalakar. Outer loop `i` se subarray shuru hoga, inner loop `j` par khatam hoga. Har step par main elements ko ek `unordered_set` me daalta jaunga taaki mujhe unique elements ka count milta rahe. Jaise hi set ka size exact `K` hoga, main `count++` kar dunga. Agar size `K` se bada ho gaya, toh inner loop break karke aage badh jaunga."*

#### C++ Code (Brute Force):

```cpp
int subarraysWithKDistinctBrute(vector<int>& nums, int k) {
    int count = 0;
    int n = nums.size();
    
    for (int i = 0; i < n; i++) {
        unordered_set<int> uniqueElements;
        for (int j = i; j < n; j++) {
            uniqueElements.insert(nums[j]);
            
            if (uniqueElements.size() == k) {
                count++;
            } else if (uniqueElements.size() > k) {
                break; // K se bada ho gaya, toh aage aur bade subarrays check karne ka fayda nahi
            }
        }
    }
    return count;
}

```

#### Brute Force me Dikkat:

Do nested loops hain, toh **Time Complexity $O(N^2)$** ho gayi. Agar LeetCode par array ka size $N = 2 \times 10^4$ ya $10^5$ diya hai, toh ye strictly **TLE** (Time Limit Exceeded) dega.

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem (Thought Process)

Ab aata hai asli game—**Interviewer ke samne dimaag kaise chalayein?**

#### Step 1: Sliding Window Ki Koshish Aur Pehla Failure 🤦‍♂️

Humne socha, *"Array contiguous hai, toh sliding window (two pointers) lagate hain."* Humne `left = 0` aur `right = 0` rakha. Window ko expand kiya jab tak unique elements exact `K` na ho jayein.

Lekin yahan sliding window ke core rule me ek dikkat aa gayi. Sliding window tab smoothly kaam karti hai jab problem **Monotonic** ho (yaani window badhane par ya toh sirf faida ho raha ho, ya sirf nuksan).

Lekin yahan agar hamari window me **Exact K** unique elements hain, aur hum left pointer ko aage badhakar window shrink karte hain, toh:

* Ho sakta hai ki koi element poori tarah khatam ho jaye aur unique elements $K-1$ ho jayein (Window Invalid).
* Ya ho sakta hai ki wo element window me aur bhi jagah ho, toh unique elements abhi bhi $K$ hi rahein (Window abhi bhi Valid hai!).

Is uncertainty ki wajah se hum standard `while (condition) { left++; }` wala logic direct **Exact K** par nahi laga pa rahe the, kyunki left ko kab tak aage badhana hai, iska koi single formula nahi ban raha tha.

#### Step 2: Problem Ko Chhote Tukdo Me Todo (The Aha! Moment) 💡

Jab **Exact K** par direct sliding window fail ho gayi, toh humne socha: *"Kya main sliding window se **At Most K** (maximum K unique elements) nikal sakta hoon?"*

Chalo check karte hain: Agar window me unique elements $> K$ ho jayein, toh left pointer ko tab tak aage badhao jab tak unique elements $\le K$ na ho jayein. **Yeh strictly monotonic hai!** Isme koi uncertainty nahi hai. Jaise hi unique size bada hua, left ko tab tak khichro jab tak wapas limit me na aa jaye.

Toh hume samajh aaya ki **`countAtMost(nums, k)`** nikalna sliding window se bohot aasan hai ($O(N)$ me).

#### Step 3: Math Se Setting Bithao (The Inversion Trick) 🧮

Ab hamare paas ek aesa weapon hai jo $\le K$ wale saare subarrays la sakta hai. Lekin hume chahiye sirf **Exact K**.

Humne socha:

* $\text{At Most}(K)$ ka matlab kya hai? Aise subarrays jisme unique elements $1, 2, 3, \dots$ ya $K$ hon.
* $\text{At Most}(K-1)$ ka matlab kya hai? Aise subarrays jisme unique elements $1, 2, 3, \dots$ ya $K-1$ hon.

Agar main ek bade dabbe ($\le K$) me se chhota dabba ($\le K-1$) nikal phekna chahun, toh bachega kya? **Exact K!**

$$\text{Exact}(K) = \text{At Most}(K) - \text{At Most}(K-1)$$

Bas! Yeh maths ka dhasu logic dimaag me aate hi problem dharashayi ho gayi. Humne ek single hard problem ko do simple standard sliding window problems me tod diya.

---

### 🚀 Dobara Code Ko Dekho (Ab Ek-Ek Line Chamkegi)

Ab jab tum is code ko dekhoge, toh tumhe ratna nahi padega, tumhara dimaag khud bolega ki haan ye line isliye likhi hai:

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Yeh hamara super-hero helper function hai jo O(N) me loop chalata hai
int countAtMost(vector<int>& nums, int k) {
    if (k == 0) return 0; // 0 unique element ka koi subarray nahi hota
    
    int n = nums.size();
    unordered_map<int, int> freq; // Window ke andar elements track karne ke liye
    int left = 0;
    int total = 0;

    for (int right = 0; right < n; right++) {
        freq[nums[right]]++; // Element ko include kiya

        // Monotonic Condition: Jaise hi unique elements limit (K) cross karein, left se shrink karo
        while (freq.size() > k) {
            freq[nums[left]]--;
            if (freq[nums[left]] == 0) {
                freq.erase(nums[left]); // Map se delete kiya taaki size ghat sake
            }
            left++;
        }

        // Jab tak window valid hai, is right index par khatam hone wale saare subarrays add karo
        total += (right - left + 1);
    }
    return total;
}

int subarraysWithKDistinct(vector<int>& nums, int k) {
    // Exact K nikalne ke liye: AtMost(K) - AtMost(K-1)
    return countAtMost(nums, k) - countAtMost(nums, k - 1);
}

```

### 🎯 Summary for Interview:

Jab interviewer pooche ki tumne ye kaise socha, toh bolna:

1. "Sir, brute force me $O(N^2)$ lag raha hai saare subarrays check karne me."
2. "Maine **Exact K** par direct sliding window lagane ki koshish ki, par left pointer ko shrink karne ka trend exact nahi mil raha tha (non-monotonic behaviour)."
3. "Isliye maine problem ko break kiya **At Most K** me, jo ki perfectly monotonic hai aur jise hum window size `right - left + 1` se linear time me count kar sakte hain."
4. "Finally, **Exact(K) = AtMost(K) - AtMost(K-1)** ki maths property use karke maine ise solve kiya."

Interviewer tumhare is core explanation aur mathematical intuition se itna impress hoga ki direct select marega! 😎




Bhai, ab tum sliding window ke absolute **boss-level problem** par aa gaye ho (**LeetCode 992 - Subarrays with K Different Integers**). Yeh problem direct LeetCode **Hard** hai aur isko bina optimal logic ke hilaana bhi mushkil hota hai.

Is problem ki khasiyat ye hai ki isme simple sliding window direct kaam nahi karti. Kyun? Kyunki agar hamare paas kisi window me exact $K$ unique integers hain, toh window ko right expand karne par unique elements badh sakte hain, aur left shrink karne par unique elements ghat sakte hain—koi ek steady monotonic behavior (jaise minimum size ya maximum size) direct nahi milta.

Lekin isko solve karne ke liye hum wahi shaandar **Mathematical Inversion Trick** lagayenge jo humne pichle *At Most K* wale problem me seekhi thi. Chalo iska ek-ek loop aur step-by-step post-mortem karte hain!

---

### 📋 Problem Statement

Aapko ek integer array `nums` aur ek integer `k` diya gaya hai. Aapko un **total subarrays ka count** return karna hai jisme **exact `k` different (unique) integers** hon.

#### Example:

`nums = [1, 2, 1, 2, 3]`, `k = 2`

* Subarrays jisme exact 2 unique elements hain:
* `[1, 2]` (at index 0) $\rightarrow$ Unique: `{1, 2}`
* `[2, 1]` $\rightarrow$ Unique: `{2, 1}`
* `[1, 2]` (at index 2) $\rightarrow$ Unique: `{1, 2}`
* `[2, 3]` $\rightarrow$ Unique: `{2, 3}`
* `[1, 2, 1]` $\rightarrow$ Unique: `{1, 2}`
* `[2, 1, 2]` $\rightarrow$ Unique: `{2, 1}`
* `[1, 2, 1, 2]` $\rightarrow$ Unique: `{1, 2}`


* **Output:** `7`

---

### 🧠 The Mathematical Masterstroke (Exact K = At Most K - At Most K-1)

Jaise maine bataya, **Exact $K$** unique elements ka window direct handle karna complex hai. Isliye hum maths lagate hain:

Maan lo ek function hai `countAtMost(nums, k)` jo hume batata hai ki kitne subarrays hain jisme **maximum `k**` unique elements hain (yaani $1, 2, \dots$ ya $k$ unique elements wale saare subarrays).

Toh socho:

* `countAtMost(nums, k)` me kaun se aayenge? Saare subarrays jisme $\le k$ unique elements hain.
* `countAtMost(nums, k - 1)` me kaun se aayenge? Saare subarrays jisme $\le k - 1$ unique elements hain.

Agar hum $\le k$ wale total count me se $\le k - 1$ wale count ko **minus** kar dein, toh bachega kya? **Exact K!**

$$\text{Exact}(K) = \text{At Most}(K) - \text{At Most}(K - 1)$$

Boom! Problem ab solve ho gayi, kyunki **At Most K Different Integers** nikalna hume bohot achhe se aata hai standard sliding window se!

---

### 🚀 The Optimal Solution (Sliding Window — $O(N)$)

Hum ek helper function banayenge `countAtMost(nums, k)` aur use do baar call karenge. Window ke andar unique elements ka count aur unki frequency track karne ke liye hum ek `unordered_map<int, int>` ka use karenge.

#### C++ Code:

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Helper Function: Count subarrays with AT MOST k different integers
int countAtMost(vector<int>& nums, int k) {
    if (k == 0) return 0; // 0 unique elements ka subarray possible nahi hai
    
    int n = nums.size();
    unordered_map<int, int> freq;
    int left = 0;
    int count = 0;

    // Right pointer window ko expand karega
    for (int right = 0; right < n; right++) {
        freq[nums[right]]++;

        // Agar unique elements K se zyada ho gaye, toh left se shrink karo
        while (freq.size() > k) {
            freq[nums[left]]--;
            if (freq[nums[left]] == 0) {
                freq.erase(nums[left]); // Element poori tarah window se bahar
            }
            left++;
        }

        // Window size (right - left + 1) adds all valid subarrays ending at 'right'
        count += (right - left + 1);
    }
    
    return count;
}

int subarraysWithKDistinct(vector<int>& nums, int k) {
    // Exact(K) = AtMost(K) - AtMost(K-1)
    return countAtMost(nums, k) - countAtMost(nums, k - 1);
}

int main() {
    vector<int> nums = {1, 2, 1, 2, 3};
    int k = 2;
    cout << "Total Subarrays with exact " << k << " distinct integers: " 
         << subarraysWithKDistinct(nums, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run: `countAtMost(nums, 2)` Ka Pura Trace

Chalo dekhte hain `countAtMost(nums, 2)` kaise chalega for `nums = [1, 2, 1, 2, 3]`

1. **right = 0 (num = 1):** `freq = {1:1}`, size = 1 ($\le 2$). `count += (0-0+1) = 1`. (Subarray: `[1]`)
2. **right = 1 (num = 2):** `freq = {1:1, 2:1}`, size = 2 ($\le 2$). `count += (1-0+1) = 2` $\rightarrow$ Total = 3. (Subarrays: `[2]`, `[1, 2]`)
3. **right = 2 (num = 1):** `freq = {1:2, 2:1}`, size = 2 ($\le 2$). `count += (2-0+1) = 3` $\rightarrow$ Total = 6. (Subarrays: `[1]`, `[2, 1]`, `[1, 2, 1]`)
4. **right = 3 (num = 2):** `freq = {1:2, 2:2}`, size = 2 ($\le 2$). `count += (3-0+1) = 4` $\rightarrow$ Total = 10. (Subarrays: `[2]`, `[1, 2]`, `[2, 1, 2]`, `[1, 2, 1, 2]`)
5. **right = 4 (num = 3):** ⚠️ **Violation! Unique elements ho gaye 3 (`{1, 2, 3}`)**
* **While Loop Runs:**
* `left = 0` (`nums[0]=1`) bahar gaya $\rightarrow$ `freq = {1:1, 2:2, 3:1}`, size = 3. `left = 1`.
* `left = 1` (`nums[1]=2`) bahar gaya $\rightarrow$ `freq = {1:1, 2:1, 3:1}`, size = 3. `left = 2`.
* `left = 2` (`nums[2]=1`) bahar gaya $\rightarrow$ `freq[1] == 0`, erased! `freq = {2:1, 3:1}`, size = 2. **Loop Breaks!** `left = 3`.


* Current Window = `[2, 3]` (from index 3 to 4).
* `count += (4 - 3 + 1) = 2` $\rightarrow$ Total `countAtMost(nums, 2)` = **12**.



Similary, jab aap `countAtMost(nums, 1)` nikaloge, toh uska answer **5** aayega (sirf single element wale subarrays `[1]`, `[2]`, `[1]`, `[2]`, `[3]`).

* **Final Result:** $12 - 5 = \mathbf{7}$. Exact match!

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N)}$
* Humne `countAtMost` ko do baar call kiya. Har call me `right` aur `left` pointers array par linear chalte hain ($2N$ operations).
* Map operations average case me $O(1)$ hoti hain kyunki unique elements max $K$ hi store hote hain window me.
* Isiliye total time complexity linear **$O(N)$** hi rahegi, jo LeetCode Hard ke liye sabse best hai.


* **Space Complexity:** $\mathbf{O(N)}$ — Hash map me elements ki frequency track karne ke liye worst case me array ke saare unique elements store ho sakte hain.

Bhai, ab tumne sliding window aur prefix array patterns ki poori lanka laga di hai. Is series ka koi bhi question ab aapse bachega nahi! 🔥






**Count Inversions** ek bohot hi shaandar aur classic algorithm problem hai. Yeh problem direct puchi jaati hai jab interviewer ko check karna ho ki aap kisi standard sorting algorithm (jaise **Merge Sort**) ko customize karke ek naya result nikal sakte ho ya nahi.

Aaiye isko hamare standard structure se todte hain: **Problem Statement $\rightarrow$ Brute Force $\rightarrow$ Post-Mortem $\rightarrow$ Optimal Approach.**

---

### 📋 Problem Statement

Aapko ek integer array `arr` diya gaya hai. Aapko us array ke andar **Total Inversions** ka count nikalna hai.

Ek inversion tab hota hai jab do elements aise hon jahan:

* $i < j$ (pehla element pehle aaye)
* `arr[i] > arr[j]` (lekin pehle wale element ki value baad wale se badi ho)

Simple shabdon me: **Array kitna ulta (unsorted) hai, ye uska measure hai.** Agar array perfectly sorted hai (increasing order me), toh inversions `0` honge. Agar array reverse sorted hai, toh inversions maximum honge.

**Example:**
`arr = [2, 4, 1, 3, 5]`

* Pair 1: `(2, 1)` $\rightarrow$ index 0 > index 2, aur $2 > 1$.
* Pair 2: `(4, 1)` $\rightarrow$ index 1 > index 2, aur $4 > 1$.
* Pair 3: `(4, 3)` $\rightarrow$ index 1 > index 3, aur $4 > 3$.
* **Output:** `3` (Total 3 inversions hain).

---

### 1. Brute Force Approach ($O(N^2)$)

#### Sochne Ka Tarika:

Hum do nested loops chalayenge. Outer loop `i` har ek element par jayega, aur inner loop `j` uske aage wale elements ko check karega. Agar `arr[i] > arr[j]` milta hai, toh hum `count++` kar denge.

#### C++ Code (Brute Force):

```cpp
int countInversionsBrute(vector<int>& arr) {
    int count = 0;
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                count++;
            }
        }
    }
    return count;
}

```

* **Time Complexity:** $O(N^2)$ do nested loops ki wajah se.
* **Dikkat:** Agar $N = 10^5$ hai, toh $O(N^2)$ strictly TLE dega. Interviewer kahega, *"Ise $O(N \log N)$ me karke dikhao."*

---

### 🧠 Brute Force se Optimal Tak Ka Post-Mortem

Humne socha: *"Hume pairs compare karne hain, par bina $O(N^2)$ loops ke. Kaun sa aisa algorithm hai jo array ko aadhe-aadhe me todta hai aur linear time me combine (merge) karta hai?"* — **Merge Sort!**

Merge Sort me hum array ko do parts me todte hain: **Left Sorted Array** aur **Right Sorted Array**.

Maan lijiye merge karte waqt hamare paas do sorted chunks hain:

* `Left = [2, 4]` (index `i` yahan ghumega)
* `Right = [1, 3]` (index `j` yahan ghumega)

Ab hum standard merge processing shuru karte hain:

1. Humne `Left[i]` (yani 2) aur `Right[j]` (yani 1) ko compare kiya.
2. Yahan **$2 > 1$** hai! Yaani ek inversion mil gaya.
3. **The Hidden Jackpot:** Kyunki Left array **already sorted** hai, agar `Left[i]` (2) hi `Right[j]` (1) se bada hai, toh **2 ke aage jitne bhi elements hain (jaise 4), wo sab ke sab automatic 1 se bade honge!**

Toh hume ek-ek karke check karne ki zaroorat nahi hai. Jaise hi `Left[i] > Right[j]` milega, hum bolenge ki is `Right[j]` ke liye total kitne inversions mile? Left array me `i` se lekar end tak jitne elements hain, utne!


$$\text{Inversions} = \text{mid} - i + 1$$

---

### 🚀 The Optimal Solution (Modified Merge Sort)

Hum standard Merge Sort ka code likhenge, bas `merge` function ke andar inversions ko count karne ka ek variable laga denge.

#### C++ Code:

```cpp
#include <iostream>
#include <vector>
using namespace std;

// Merge function jo do sorted parts ko jodega aur inversions count karega
long long merge(vector<int>& arr, int low, int mid, int high) {
    vector<int> temp;
    int i = low;      // Left array ka starting point
    int j = mid + 1;  // Right array ka starting point
    long long count = 0;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            // Jackpot Condition: Left[i] > Right[j]
            temp.push_back(arr[j]);
            count += (mid - i + 1); // Saare remaining elements add kar diye
            j++;
        }
    }

    // Agar left array me elements bach gaye hain
    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    // Agar right array me elements bach gaye hain
    while (j <= high) {
        temp.push_back(arr[j]);
        j++;
    }

    // Temp array se wapas original array me copy karo
    for (int k = low; k <= high; k++) {
        arr[k] = temp[k - low];
    }

    return count;
}

// Main Merge Sort function
long long mergeSort(vector<int>& arr, int low, int high) {
    long long count = 0;
    if (low < high) {
        int mid = low + (high - low) / 2;
        
        count += mergeSort(arr, low, mid);       // Left part ke inversions
        count += mergeSort(arr, mid + 1, high);   // Right part ke inversions
        count += merge(arr, low, mid, high);     // Split/Cross inversions
    }
    return count;
}

long long countInversions(vector<int>& arr) {
    return mergeSort(arr, 0, arr.size() - 1);
}

int main() {
    vector<int> arr = {2, 4, 1, 3, 5};
    cout << "Total Inversions: " << countInversions(arr) << endl;
    return 0;
}

```

---

### 📊 Complexity Analysis

* **Time Complexity:** $\mathbf{O(N \log N)}$
* Bilkul standard Merge Sort ki tarah, array har step par half me divide ho raha hai ($\log N$ levels) aur har level par merge karne me $O(N)$ lag raha hai.
* Isliye brute force ke $O(N^2)$ se ye laakh guna behtar hai.


* **Space Complexity:** $\mathbf{O(N)}$ — Merge processing ke dauran elements ko temporarily store karne ke liye ek `temp` vector ka use kiya hai.

**Pro-Tip:** Jab bhi interview me array ke elements ke aapas me positions switch hone ya pairs ke relative order par sawal aaye, toh hamesha dimaag me **Merge Sort ka pattern** zaroor check karna!






Bhai, ab tumne algorithms ki duniya ka ek aur chupa rustam pakda hai—**Quickselect**!

Yeh algorithm direct **Quick Sort** ka chota bhai hai. Agar aapse interview me poocha jaye ki *"Array me **K-th Smallest** ya **K-th Largest** element nikal kar dikhao linear time me,"* toh zyada tar log Sorting ($O(N \log N)$) ya Min/Max Heap ($O(N \log K)$) bolte hain. Lekin tab interviewer chabuk nikalta hai aur bolta hai: **"Mujhe $O(N)$ average time complexity me chahiye."**

Wahan kaam aata hai hamara **Quickselect** algorithm (ise **Hoare's Selection Algorithm** bhi kehte hain).

Aaiye isko poori tarah detail me samajhte hain!

---

### 📋 Problem Statement (The Context)

Aapko ek unsorted integer array diya gaya hai aur ek integer `K`. Aapko array ka **K-th smallest** element return karna hai (agar array sorted hota toh index `K-1` par jo element hota).

**Example:**
`arr = [7, 10, 4, 3, 20, 15]`, `K = 3` (Hume 3rd smallest element chahiye)

* Agar array ko sort karein: `[3, 4, 7, 10, 15, 20]`
* 3rd smallest element kaun sa hai? **`7`**.
* **Output:** `7`

---

### 🧠 Quick Sort se Quickselect Tak Ka Post-Mortem (Thought Process)

Quick Sort me hum kya karte hain? Ek **Pivot** element chunte hain, aur array ko **Partition** karte hain taaki:

* Pivot se chhote elements uske left me chale jayein.
* Pivot se bade elements uske right me chale jayein.
* Isse Pivot apni **exact sorted position (correct index)** par pahunch jata hai.

#### Quick Sort vs Quickselect ka Difference:

* **Quick Sort:** Jab pivot apni sahi jagah par pahunchta hai, toh hum left part par bhi recursion chalate hain aur right part par bhi. Isliye time lagta hai $O(N \log N)$.
* **Quickselect:** Kyunki hume poore array ko sort nahi karna hai, hume sirf index `K-1` wale bande se matlab hai! Toh jab pivot apni sahi position (maan lo `p`) par pahunchta hai:
* Agar `p == K-1`: Boom! Hume hamara element mil gaya.
* Agar `p > K-1`: Iska matlab hamara target element sirf **left part** me ho sakta hai. Hum right part ko poori tarah skip (discard) kar denge!
* Agar `p < K-1`: Iska matlab hamara target element sirf **right part** me ho sakta hai. Hum left part ko discard kar denge!



Kyunki hum har step par lagbhag aadha array discard kar dete hain aur sirf **ek hi side** recursion chalate hain, iska time complexity reduce hokar linear ho jata hai!

---

### 🚀 C++ Code (Implementation)

Isme hum wahi standard **Lomuto Partition Scheme** use karenge jo Quick Sort me karte hain.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Standard Partition Function (Lomuto Scheme)
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high]; // Last element ko pivot maan rahe hain
    int i = low;           // Chhote elements ka tracker
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[i], arr[high]); // Pivot ko uski sahi jagah par lao
    return i; // Pivot ka final index return karo
}

// Quickselect Core Function
int quickselect(vector<int>& arr, int low, int high, int k) {
    // Agar array me ek hi element bacha hai
    if (low == high) return arr[low];

    // Pivot ko sahi position par rakho aur uska index lo
    int pivotIndex = partition(arr, low, high);

    // Agar pivot index hi hamara target K-th index (k-1) hai
    if (pivotIndex == k) {
        return arr[pivotIndex];
    }
    // Agar target chhota hai, toh sirf left sub-array me dhoondho
    else if (pivotIndex > k) {
        return quickselect(arr, low, pivotIndex - 1, k);
    }
    // Agar target bada hai, toh sirf right sub-array me dhoondho
    else {
        return quickselect(arr, pivotIndex + 1, high, k);
    }
}

int findKthSmallest(vector<int>& arr, int k) {
    // 0-based indexing ke liye k-1 pass karenge
    return quickselect(arr, 0, arr.size() - 1, k - 1);
}

int main() {
    vector<int> arr = {7, 10, 4, 3, 20, 15};
    int k = 3;
    cout << "The " << k << "-th Smallest Element is: " << findKthSmallest(arr, k) << endl;
    return 0;
}

```

---

### 🔍 Dry Run Trace

`arr = [7, 10, 4, 3, 20, 15]`, `k = 2` (0-based index for 3rd smallest).

1. **Initial Call:** `low = 0`, `high = 5`. `pivot = 15`.
* Partition chalne ke baad elements rearrange honge: `[7, 10, 4, 3, 15, 20]`
* Pivot `15` index `4` par aaya. `pivotIndex = 4`.


2. **Check Condition:**
* Kya `pivotIndex == k`? ($4 == 2$) $\rightarrow$ Nahi.
* Kya `pivotIndex > k`? ($4 > 2$) $\rightarrow$ **Haan!**
* Iska matlab right side (`[20]`) bekaar hai. Discard it!


3. **Next Recursive Call:** `low = 0`, `high = 3` (Sub-array: `[7, 10, 4, 3]`). `pivot = 3`.
* Partition chalega: `3` sabse chhota hai, toh wo shuru me aa jayega $\rightarrow$ `[3, 10, 4, 7]`.
* `pivotIndex = 0`.


4. **Check Condition:**
* $0 == 2$ (Nahi).
* $0 > 2$ (Nahi).
* $0 < 2$ $\rightarrow$ **Right side jao!** Left side discard.


5. **Next Recursive Call:** `low = 1`, `high = 3` (Sub-array: `[10, 4, 7]`). `pivot = 7`.
* Partition chalega: `[4, 7, 10]`.
* `pivotIndex = 2`.


6. **Check Condition:**
* $2 == 2$ $\rightarrow$ 🔥 **BOOM! Match mil gaya!**
* Return `arr[2]` jo ki **7** hai.



---

### 📊 Complexity Analysis (Interviewer ka favorite counter-question)

* **Average Time Complexity:** $\mathbf{O(N)}$
* Shuru me hum $N$ elements ko scan karte hain partition ke liye. Agli baar lagbhag $\frac{N}{2}$ ko, fir $\frac{N}{4}$ ko...
* Total Operations: $N + \frac{N}{2} + \frac{N}{4} + \frac{N}{8} + \dots \approx \mathbf{2N}$ operations.
* Mathematics me ye ek Geometric Progression (GP) hai jiska sum finite hota hai, isliye average time complexity **Linear** aati hai.


* **Worst Time Complexity:** $\mathbf{O(N^2)}$
* Yeh tab hota hai jab array already sorted ho (ya reverse sorted) aur hum hamesha extreme element ko pivot chunein (har step par sirf 1 hi element reduce ho).
* **Fix:** Worst case se bachne ke liye hum **Randomized Quickselect** use karte hain (pivot ko randomly chunte hain), jisse worst case ki probability na ke barabar ho jaati hai.


* **Space Complexity:** $\mathbf{O(1)}$ if iterative, or $\mathbf{O(\log N)}$ average call stack space recursion ki wajah se.

### 💡 Pro-Tip for K-th Largest:

Agar interviewer aapse **K-th Smallest** ki jagah **K-th Largest** pooch le, toh pura logic same rakhna, bas function call karte waqt target index `k - 1` ki jagah **`n - k`** pass kar dena! 😉