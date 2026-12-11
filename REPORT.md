# Complexity and Stock Profit Assignment

**Starter source:** [Yahayaahmadsani/CE101-leetcode, `original.c`](https://github.com/Yahayaahmadsani/CE101-leetcode/blob/main/original.c)  
**Compiler used:** Apple Clang 21.0.0, `-std=c99 -Wall -Wextra -pedantic`  
**Reproducibility:** Run the commands in the “Compile and run” section from this folder.
CE101 REPORT
LeetCode Algorithm Analysis and Optimization Using C and AI 

Yahaya Ahmad Sni
230502728
https://github.com/Yahayaahmadsani
## Question 1: Complexity basics

### a) Time complexity

Time complexity describes how the number of basic operations an algorithm performs grows as the input size `n` grows. It is about growth, not an exact number of seconds; seconds also depend on the computer, compiler, and input values.

### b) Space complexity

Space complexity describes how the memory requirement grows with input size. **Auxiliary space** is the additional working memory an algorithm uses, excluding the input itself. For example, scanning an input array while keeping just two integer variables uses O(1) auxiliary space. Making a second array with one entry for every input item uses O(n) auxiliary space.

### c) Big O notation

Big O describes an upper bound on the growth rate, ignoring constant factors and smaller terms. It lets us compare how algorithms scale.

| Big O | Example | If `n` doubles |
|---|---|---|
| O(1) | Read `items[0]` | Work stays about the same |
| O(n) | Visit each item once | Work roughly doubles |
| O(n²) | Compare every item with every item using two nested loops | Work roughly quadruples |

### d) Example code

[complexity_example.c](complexity_example.c) has two nested loops. It increments `steps` once for every pair `(i, j)`, so the exact counted operation happens `n × n` times.

```text
n=10: 100 counted steps
n=100: 10000 counted steps
n=1000: 1000000 counted steps
```

This is O(n²) (more precisely, Θ(n²)): doubling `n` multiplies the counted operations by four.

### e) Why efficiency matters

Programmers care about efficiency because input sizes grow. A quadratic algorithm that checks every pair performs about 1,000,000 pair operations at `n=1,000`, and about 1,000,000,000 at `n=1,000,000`. A one-pass algorithm would visit only about one million items at that larger size. The right choice can make a program finish quickly and use less memory instead of becoming impractical.

## Question 2: Explain the starter C program

### a) The problem

`maxProfit()` solves the single-transaction stock-profit problem (LeetCode 121). Given daily prices, it returns the largest possible `sell price - buy price`. The buy day must come before the sell day. If no later day has a higher price, the answer is zero, meaning no transaction is better than a loss.

### b) The variables

| Name | What it stores |
|---|---|
| `prices` | Pointer to the input array of daily prices |
| `pricesSize` | Number of elements in that array |
| `bestForBuy` | A variable-length array; each entry stores the best non-negative profit possible if buying on that index's day |
| `buy` | Index of the current candidate buy day in the nested loops |
| `sell` | Index of a later candidate sell day |
| `profit` | `prices[sell] - prices[buy]` for the current pair |
| `maxProfitFound` | Largest value found while scanning all `bestForBuy` entries |

The final scan calls its index `i`; it is not one of the named variables in the prompt, but it indexes `bestForBuy`.

### c) Loops and conditions

There are three `for` loops: the outer loop picks each buy day; the inner loop checks every later sell day for that buy; and the final loop finds the largest value in `bestForBuy`. Together the first two are nested.

The function first checks `pricesSize < 2`. With fewer than two days, there cannot be a buy and a later sell, so it immediately returns zero. Within the nested loops, `if (profit > bestForBuy[buy])` saves a better profit for the current buy day. In the final loop, `if (bestForBuy[i] > maxProfitFound)` updates the overall best result.

### d) What happens in `main()`

`prices1` is `{7, 1, 5, 3, 6, 4}` and `prices2` is `{7, 6, 4, 3, 1}`. `sizeof(prices1)` gives the array's total byte size, and `sizeof(prices1[0])` gives the size of one element. Their quotient is the number of array elements (six); `n1` and `n2` hold these lengths. The length is passed because a C function receiving an array parameter sees it as a pointer and cannot recover the array length with `sizeof` inside the function.

## Question 3: Run and test the starter program

### a) Prediction before running

For Test 1, I predicted **5**: buying at 1 (day 2) and selling later at 6 (day 5) gives 5. For Test 2, I predicted **0**: prices only fall, so every legal buy-then-sell transaction loses money; doing nothing yields zero.

### b) Compile and run

I used Apple Clang 21.0.0, in C99 mode, with warnings enabled:

```sh
clang -std=c99 -Wall -Wextra -pedantic original.c -o original
./original
```

The output was saved from the actual program run and rendered as a terminal-style PNG at [test_original.png](test_original.png). It is an image of the captured output, not a raw operating-system screen capture.

### c) Comparison

| Test | Predicted | Actual | Reason |
|---|---:|---:|---|
| Test 1 `{7,1,5,3,6,4}` | 5 | 5 | Buy at 1, sell later at 6 |
| Test 2 `{7,6,4,3,1}` | 0 | 0 | No profitable later sale; zero is the best allowed result |

Both predictions matched the program.

### d) Trace table for Test 1

The `profits checked` column lists the computed `sell price - buy price` values in order. `bestForBuy` is the completed value for that buy day. The original computes `maxProfitFound` in its separate, final loop; the last column shows the running value of that final scan after it has included the current row's `bestForBuy` entry.

| Buy day (1-based) | Price | Profits checked for later days | `bestForBuy` | `maxProfitFound` after final scan reaches this entry |
|---:|---:|---|---:|---:|
| 1 | 7 | -6, -2, -4, -1, -3 | 0 | 0 |
| 2 | 1 | 4, 2, 5, 3 | 5 | 5 |
| 3 | 5 | -2, 1, -1 | 1 | 5 |
| 4 | 3 | 3, 1 | 3 | 5 |
| 5 | 6 | -2 | 0 | 5 |
| 6 | 4 | none | 0 | 5 |

### e) Two new tests

I chose one edge case with a single day (there is no legal buy/sell pair) and a mixed sequence where the best transaction is not between adjacent days.

| Test input | Expected | Actual on original | Actual on optimized | Why |
|---|---:|---:|---:|---|
| `{5}` | 0 | 0 | 0 | One-day edge case; the function's size check returns zero |
| `{3,8,2,10,1,6}` | 8 | 8 | 8 | Buy at 2 and sell later at 10 gives the largest profit |

I ran the original on these extra cases using `extra_tests.c` (which includes the starter's function) and the optimized build on all four cases. The original extra-test output was saved from the actual program run and rendered as a terminal-style PNG at [extra_tests.png](extra_tests.png). It is an image of the captured output, not a raw operating-system screen capture. The exact commands are below.

## Question 4: Make it faster

### a) Time complexity of the original

The original is O(n²), and in fact Θ(n²). For every buy index, the inner loop visits every later sell index. That is `n(n-1)/2` buy/sell pairs, followed by a final O(n) scan of `bestForBuy`. The quadratic term dominates.

### b) Repeated work

For every buy day, the program revisits the prices of all later days to find that buy day's best sale. The same later prices are therefore read and compared repeatedly for different buy days.

### c) Idea of the faster algorithm

Scan once from left to right. Keep the lowest price seen so far as a possible earlier buy. For each current price, calculate the profit from that lowest earlier price, update the best profit, then update the minimum price. Because the minimum is drawn only from earlier days, the buy-before-sell rule is preserved.

### d) Implementation and test

[optimized_time.c](optimized_time.c) implements the one-pass method. I compiled and ran both programs and separately ran the two new tests against the original function. Results:

| Input | Original result | Optimized result |
|---|---:|---:|
| `{7,1,5,3,6,4}` | 5 | 5 |
| `{7,6,4,3,1}` | 0 | 0 |
| `{5}` | 0 | 0 |
| `{3,8,2,10,1,6}` | 8 | 8 |

### e) Comparison

| Version | Loop work | Time growth |
|---|---|---|
| Original | Nested buy/sell loops plus one scan of the results | Θ(n²) pair checks plus Θ(n) scan |
| Optimized | One loop through the prices | Θ(n) |

The original's pair checks grow from `n(n-1)/2`; doubling input size makes this part about four times larger. The one-pass version's iterations grow in direct proportion to `n`, so doubling the input roughly doubles its work.

## Question 5: Memory and AI

### a) Auxiliary space of the original

`bestForBuy` is a variable-length array with one integer for each price, so it uses Θ(n) auxiliary space. The loop indices and other integer variables use O(1) additional space. The input array itself is not counted as auxiliary space.

### b) Reducing memory

Yes. The optimized scan does not need to remember a separate best answer for every buy day. It keeps only `minPrice` and `maxProfitFound` (plus a loop index and temporary `profit`), so its auxiliary space is O(1).

### c) Comparison table

| Version | Time complexity | Auxiliary space |
|---|---|---|
| Original | Θ(n²) | Θ(n) |
| Optimized one-pass | Θ(n) | O(1) |

The optimized version improves both time and auxiliary space for this problem, with no loss in the returned maximum profit for the tested cases.

### d) AI use

AI helped explain the nested-loop cost, derive the one-pass minimum-so-far method, draft the trace, and organize the report. These are three exact excerpts from prompts actually typed in this chat (the supplied assignment instructions):

1. “What space complexity and auxiliary space mean, with an example”
2. “What Big O describes; a small table of O(1), O(n) and O(n²) with an example each; what happens to each when n doubles”
3. “Your own two inputs (one edge case), expected and actual results, why you chose them, and your screenshot extra_tests.png”

An initial AI plan was to make a stand-in starter because no C file was present locally. After the repository link was supplied, I changed that approach and used the repository's exact `original.c`. I rejected the stand-in because it could have differed from the assigned code. I checked the final advice by compiling both versions with warnings enabled, running the starter and extra cases, and comparing their output. No external AI tools or additional AI prompts were used.

## Commands used

```sh
clang -std=c99 -Wall -Wextra -pedantic original.c -o original
./original
clang -std=c99 -Wall -Wextra -pedantic extra_tests.c -o extra_tests
./extra_tests
clang -std=c99 -Wall -Wextra -pedantic optimized_time.c -o optimized_time
./optimized_time
clang -std=c99 -Wall -Wextra -pedantic complexity_example.c -o complexity_example
./complexity_example
```
