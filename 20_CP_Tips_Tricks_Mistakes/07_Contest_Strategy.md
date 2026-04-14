# Contest Strategy & Time Management

Competitive Programming is not just about knowing algorithms; it's heavily about **strategy and execution** under time pressure.

## 1. The Pre-Contest Routine
*   **Template Setup:** Have your standard C++ template ready and open in your IDE.
*   **Environment:** Ensure your environment (compiler, snippets, debug macros) is fully functional.
*   **Mindset:** Treat the contest as a clean slate. Don't worry about previous rating drops.

## 2. Reading and Choosing Problems
1.  **Read A, B, and C:** Don't just blindly read and code A. Read A, then B. Sometimes B is easier to code than A! Read all early problems before starting typing.
2.  **Look for Constraints:** 
    *   $N \le 10 \implies O(N!)$ or $O(3^N)$ (Backtracking / Mask DP / Combinatorics).
    *   $N \le 20 \implies O(2^N)$ (Bitmask / Meet in the Middle).
    *   $N \le 100 \implies O(N^3)$ or $O(N^4)$ (Floyd Warshall, DP, Matrix Exponentiation).
    *   $N \le 10^3 \implies O(N^2)$ (DP, nested loops).
    *   $N \le 10^5 \implies O(N \log N)$ (Sorting, Binary Search, Segment Trees, Priority Queue).
    *   $N \le 10^9 \implies O(\sqrt{N})$ or $O(\log N)$ or $O(1)$ (Number Theory, Binary Search the Answer, Math).

## 3. The 20-Minute Rule
*   If you are stuck on a problem for 20 minutes without a clear implementation path: **STOP**.
*   Move to the next problem or read the scoreboard. 
*   **Let your subconscious work on it.** Often, coming back after 10 minutes makes the solution obvious.

## 4. Avoiding Penalties (WA / TLE)
*   **Never Submit Blindly:** Do not hit submit just because the sample tests passed. 
*   **Mental Checklist before Submit:**
    1.  *Did I use long long?*
    2.  *Are my array bounds large enough?* (e.g., $10^5 + 5$)
    3.  *What happens if $N=1$, $0$, or an empty array?* (Edge Cases)
    4.  *Have I cleared global arrays/vectors if there are multi-testcases?*
    5.  *Are there trailing spaces formatting issues?*
*   **Stress Testing:** If you get WA and can't find it, write a brute force. Generate small random inputs until brute force gives a different answer from your optimized code.

## 5. The Scoreboard is Your Friend
*   After 30 minutes, look at the scoreboard. 
*   If you see 500 people solved Problem C, but only 50 solved Problem B... **Skip B and read C immediately.** The difficulty order is often deceptive!
*   Look at the "Penalty Time". If people who solved C have 3-4 penalties on average, it hints that C has a very tricky edge case.

## 6. Rubber Duck Debugging
*   When debugging a Wrong Answer where the logic "seems perfectly fine", explain your code line by line to an imaginary duck (or out loud). You'll often hear yourself say something that contradicts your actual code.

## 7. Post-Contest (Upsolving)
*   **Crucial Rule:** Always upsolve *at least one problem* you couldn't solve during the contest. 
*   If you only ever solve problems you already know how to solve, your rating will stay stagnant forever. Growth happens in the upsolve.
