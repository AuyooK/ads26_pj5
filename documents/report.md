# ADS Project 5: Shopping With Coupons

## Selecting Purchases from an Implicit Price Matrix

**Course:** Advanced Data Structures and Algorithm Analysis
**Problem:** 8-1 Shopping With Coupons
**Authors:** Lichen Zhang, Xiecheng Tan, Qingkai Zhang
**Date:** 2026-12-14

## Contents

- Chapter 1: Introduction
- Chapter 2: Data Structure and Algorithm Specification
- Chapter 3: Testing Results
- Chapter 4: Analysis and Comments
- Appendix A: Reproduction
- Appendix B: Source Code
- References
- Author List
- Declaration and Signatures

# Chapter 1: Introduction

There are N items, N coupons, and a budget D. An item and a coupon may each be
used more than once, but each particular item-coupon pair may be used only
once. For example, using the first coupon on the first item does not prevent
using that coupon on the second item. It does prevent using the first pair
again. Equal numeric prices do not make two item indices identical; the same
applies to coupon indices.

Let p[i] be an item price and c[j] a coupon value. Buying pair (i,j) costs
`p[i]-c[j]`. The statement guarantees `max(c)<min(p)`, so every purchase has
a positive integer cost. We must maximize the number of purchases and then
maximize the money left among solutions with that number of purchases.

These rules turn the problem into selecting a cheapest prefix of N*N pair
costs. Constructing and sorting the entire matrix is unnecessary. We implement
two methods that use O(N) additional space: a min-heap that generates costs
in increasing order, and a threshold method that counts whole price groups.
The submitted entry point uses the threshold method. The heap method provides
a comparison with a different implementation of the same greedy choice.

# Chapter 2: Data Structure and Algorithm Specification

## 2.1 Greedy selection and the sample

Imagine that all pair costs have been sorted as `a[1]<=...<=a[N*N]`.
For any fixed k, the first k costs have the smallest possible total among
all selections of k pairs. Consequently, the answer is the largest k whose
prefix sum does not exceed D. Paying that minimum prefix sum also leaves the
largest possible balance. The proof is given in Section 4.1.

For the sample, the sorted item prices are 10, 12, 15, 20 and the coupon values
are 6, 7, 8, 9. The pair-cost matrix is:

| Item price | Coupon 6 | Coupon 7 | Coupon 8 | Coupon 9 |
| --- | --- | --- | --- | --- |
| 10 | 4 | 3 | 2 | 1 |
| 12 | 6 | 5 | 4 | 3 |
| 15 | 9 | 8 | 7 | 6 |
| 20 | 14 | 13 | 12 | 11 |

The eight cheapest costs are `1,2,3,3,4,4,5,6`. They sum to 28, leaving 2
from the budget of 30. The next cheapest cost is 6, so a ninth purchase is
impossible. The required output is `8 2`.

## 2.2 Min-heap method

Sort coupons in decreasing order. For each item, its row of discounted costs
is then increasing. A heap entry stores a cost, an item-row index, and a
coupon-column index.

1. Put the first entry of each row into a min-heap.
2. If the minimum cost exceeds the remaining money, stop.
3. Otherwise buy that pair, remove its heap entry, and insert the next entry
   from the same row if one exists.
4. Repeat until the heap is empty or no further purchase is affordable.

The heap always contains the first unconsumed cost of every unfinished row.
Its minimum is therefore the next cost in the global sorted order. Each pair
is generated once, and no visited matrix is needed. The initial entries are
passed to the priority-queue constructor together, allowing linear-time
heap construction.

The heap procedure is:

```text
HEAP-SOLVE(price,coupon,D):
    sort coupon in decreasing order
    heap <- first pair of each item row, ordered by cost
    count <- 0
    while heap is not empty and minimum(heap).cost <= D:
        (cost,row,column) <- extract-min(heap)
        D <- D-cost
        count <- count+1
        if column+1 < N:
            insert (price[row]-coupon[column+1],row,column+1)
    return (count,D)
```

## 2.3 Threshold method

Define C(t) as the number of pairs with cost at most t and S(t) as their total
cost. Because costs are positive, S(t) is nondecreasing. We find the largest
integer threshold t for which `S(t)<=D` by binary search.

Both price and coupon arrays are sorted increasingly. For a fixed price p[i],
an eligible coupon satisfies `c[j]>=p[i]-t`. Let j be the first eligible
coupon index, using zero-based indexing. There are `N-j` eligible pairs in
this row. With `prefix[k]=c[0]+...+c[k-1]`, their total is:

```text
row_count = N-j
row_sum   = p[i]*(N-j)-(prefix[N]-prefix[j])
```

When i increases, p[i]-t cannot decrease, so j only moves forward. One
threshold evaluation scans the two sorted arrays in O(N) time. Prefix sums
avoid iterating over each eligible coupon individually.

The search starts at zero, which is feasible because all costs are positive.
Its upper bound is `H=min(D,max(p)-min(c))`. No affordable pair can cost more
than D, and no pair costs more than the maximum pair cost.

After finding t, buy all C(t) pairs and set `R=D-S(t)`. If all pairs have
already been bought, the answer is complete. Otherwise, whenever an additional
purchase is possible, its price must be t+1. If all pairs at that next price
could fit, t would not have been the largest feasible threshold. Thus we buy:

```text
extra = min(N*N-C(t),R/(t+1))
answer_count = C(t)+extra
answer_left  = R-extra*(t+1)
```

If the search stops at H=D, `R/(t+1)` is zero. If it stops at the maximum
pair cost, all pairs are already included. These boundary cases need no
separate search outside the chosen interval.

For the sample, whole-group totals are:

| Threshold t | C(t) | S(t) | Affordable with D=30? |
| --- | --- | --- | --- |
| 4 | 6 | 17 | Yes |
| 5 | 7 | 22 | Yes |
| 6 | 9 | 34 | No |

The final threshold is 5. The remaining 8 dollars buy one pair of cost 6,
giving 8 purchases and 2 dollars left.

The threshold procedure is:

```text
AFFORDABLE(t,D):
    j <- 0; count <- 0; sum <- 0
    for each price p in increasing order:
        advance j while j < N and p-coupon[j] > t
        row_count <- N-j
        row_sum <- p*row_count-(prefix[N]-prefix[j])
        if row_sum > D-sum: return false
        count <- count+row_count
        sum <- sum+row_sum
    return true, count, sum

THRESHOLD-SOLVE(price,coupon,D):
    sort both arrays increasingly and build coupon prefix sums
    low <- 0; high <- min(D,max(price)-min(coupon))
    while low < high:
        mid <- low+(high-low+1)/2, rounded down
        if AFFORDABLE(mid,D): low <- mid
        else: high <- mid-1
    (_,count,sum) <- AFFORDABLE(low,D)
    extra <- min(N*N-count,(D-sum)/(low+1), rounded down)
    return (count+extra,D-sum-extra*(low+1))
```

## 2.4 Implementation details

All prices, sums, budgets, and answer fields use `long long`. Even though an
individual input value is bounded by 10^9, a row total or coupon prefix sum
can exceed a 32-bit integer. The product `1LL*N*N` is evaluated in 64 bits.

A full matrix total can be much larger than D. During a threshold check, we
test `row_sum>money-sum` before adding the row. If true, the check returns
false immediately. The accumulated sum therefore stays within the budget;
there is no need to form an overflowing total for all N*N pairs. Individual
row products and prefix sums fit in 64 bits under the input limits.

The cost predicate uses `<=t`, not `<t`, so an entire equal-price group is
counted consistently. The final partial group handles budgets that cannot
pay for every pair of the same price. Sorting retains duplicate entries and
does not merge coupons or items with equal values.

`code/shopping.cpp` reads exactly one test case and prints only the purchase
count and remaining money. `code/shopping.h` contains the two algorithms.
Testing and timing have separate entry points, so their output cannot appear
in the answer program.

## 2.5 Comment coverage

The course requires comments on at least 30 percent of source lines. The
following count includes useful inline comments and counts blank lines in
the denominator. Each C++ file independently exceeds the requirement.
Comments explain invariants, arithmetic safeguards, pair identities, and
test purposes. The build script checks this requirement before compilation.

| File | Total lines | Commented lines | Proportion |
| --- | --- | --- | --- |
| benchmark.cpp | 83 | 26 | 31.3% |
| selftest.cpp | 81 | 28 | 34.6% |
| shopping.cpp | 17 | 10 | 58.8% |
| shopping.h | 110 | 50 | 45.5% |

# Chapter 3: Testing Results

## 3.1 Environment and procedure

The experiments were run on December 14, 2026, on Windows 11 x64 with an
Intel Core Ultra 9 275HX. The compiler was MinGW-w64 GCC 15.2.0, using
`-O2 -std=c++11 -Wall -Wextra -Wpedantic`. All three programs compiled
without warnings with these options.

For each performance case, each method runs five times. The table reports
the median elapsed time measured with `std::chrono::steady_clock`.
Timing includes vector copies, sorting, allocation, and solving; it excludes
file input, output, and data generation. Both methods receive the same input
arrays and budget. The generated cases use `std::mt19937` with seed 20261214.
Recorded times describe this machine and this run, rather than a platform
time-limit guarantee. Very small measurements are sensitive to timer resolution.

## 3.2 Fixed input/output tests

The following nine cases are stored in `data/cases/`. Each expected answer
was checked against the standard-input entry point, not only the library
functions. All nine outputs matched exactly.

| Case | Purpose | Expected output | Actual output | Status |
| --- | --- | --- | --- | --- |
| sample | Statement example with unsorted arrays | 8 2 | 8 2 | PASS |
| cannot-buy | Cheapest pair exceeds the budget | 0 6 | 0 6 | PASS |
| exact-budget | One purchase uses all money | 1 0 | 1 0 | PASS |
| pair-not-reusable | Extra money cannot reuse a pair | 1 93 | 1 93 | PASS |
| partial-tie | Buy only part of an equal-price group | 5 0 | 5 0 | PASS |
| tie-remainder | Equal costs with a nonzero balance | 1 1 | 1 1 | PASS |
| small-prefix | Stop before the next cheapest pair | 2 3 | 2 3 | PASS |
| all-pairs | Every available pair is bought | 4 0 | 4 0 | PASS |
| large-values | Input values close to 10^9 | 2 999998 | 2 999998 | PASS |

No failing cases were observed in these tests, so no bug cause is reported.
If a future regression fails, the test runner stops at the first mismatch
and prints both expected and actual result fields with the case identifier.

## 3.3 Independent correctness checks

The reference implementation explicitly enumerates all N*N pair costs,
sorts them, and buys the affordable prefix. It uses neither the threshold
predicate nor the heap traversal. Enumeration is restricted to small tests.
Both optimized methods are checked against that reference.

| Test group | Number of cases | Coverage |
| --- | --- | --- |
| Fixed cases | 9 | Hand-calculated answers from Section 3.2 |
| Random cases | 12000 | N from 1 to 24; duplicates, varying budgets, unsorted arrays |
| Exhaustive two-item cases | 4464 | Prices 4..7, coupons 1..3, budgets 0..30 |
| Large boundary cases | 3 | N=100000, no affordable pair, one million purchases, 64-bit count |
| Total | 16476 | All checks passed |

The exhaustive group tries all 4*4*3*3*31 combinations. Budget zero is an
additional boundary check outside the statement's positive-budget assumption.
The last large test uses a budget of 10^10 to verify a count of 10^10; this
extends the stated budget and is not used as evidence about required input
limits or benchmark performance. The other large cases use D=10^6.

## 3.4 Performance cases and measured results

The uniform cases use item prices in 10000..19999 and coupons in 1..9999.
The unit-cost cases set every price to 2 and every coupon to 1. The
unaffordable case uses prices of 10^9 and coupons of 1. The one-cheap-row
case uses one price of 500001, all other prices of 10^9, and coupons of
500000. The all-affordable case has 100 items priced at 100 and coupons
of 99. Every benchmark uses D=10^6.

| Case | N | Purchases | Money left | Threshold (ms) | Heap (ms) |
| --- | --- | --- | --- | --- | --- |
| uniform-1000 | 1000 | 2303 | 38 | 0.052 | 0.150 |
| unit-cost-1000 | 1000 | 1000000 | 0 | 0.006 | 28.719 |
| uniform-10000 | 10000 | 10461 | 74 | 0.748 | 1.114 |
| unit-cost-10000 | 10000 | 1000000 | 0 | 0.062 | 45.510 |
| uniform-100000 | 100000 | 48355 | 18 | 8.895 | 7.980 |
| unit-cost-100000 | 100000 | 1000000 | 0 | 1.470 | 57.417 |
| unaffordable | 100000 | 0 | 1000000 | 2.979 | 1.542 |
| one-cheap-row | 100000 | 100000 | 900000 | 2.928 | 6.844 |
| all-affordable | 100 | 10000 | 990000 | 0.001 | 0.222 |

Every timed run also checks the returned count and balance. The full
precision timings are in `results/benchmark.csv`; the compiler information
and source fingerprints are in `results/environment.json`.

# Chapter 4: Analysis and Comments

## 4.1 Correctness of the greedy objective

Consider any selection of k pairs. If it contains a cost larger than an
unselected cost, exchanging those pairs does not increase its total price.
Repeating exchanges yields the k cheapest costs. Exchanges remain valid
because the only restriction is using each pair once: selecting one pair
does not consume either endpoint for other pairs.

Thus the k cheapest costs give the minimum possible expense for k purchases.
If their sum exceeds D, no selection of k purchases can fit. If their sum
does not exceed D, they provide a feasible selection. Positive costs make
these prefix sums strictly increasing, so there is a largest feasible k.
The same selection spends as little as possible for this k and therefore
maximizes the remaining balance as required.

## 4.2 Correctness of the two implementations

For the heap method, each unfinished row contributes its smallest unconsumed
entry. Any other unconsumed entry in that row is no smaller. The heap minimum
is therefore the smallest unconsumed entry in the whole matrix. Removing it
and exposing its successor preserves the invariant. The heap method follows
the globally sorted prefix until buying the next entry is impossible.

For the threshold method, the moving pointer identifies exactly the coupons
satisfying the cost bound. The row-count and prefix-sum formulas therefore
compute C(t) and S(t) correctly whenever the check succeeds. An early return
only occurs after proving that even a partial total exceeds D, so it cannot
discard a feasible threshold.

Binary search returns the largest feasible integer t in 0..H. If all pairs
are included, nothing remains to buy. Otherwise, when t<H, maximality implies
`S(t+1)>D`. There must be pairs of cost t+1, and the remaining budget cannot
pay for all of them. Buying `floor(R/(t+1))` such pairs follows the cheapest
prefix and leaves less than t+1 dollars. No more pair can then be bought.
The cases t=H=D and t=H=max_pair_cost were covered in Section 2.3. Hence both
methods produce the optimal count and the optimal remaining balance.

## 4.3 Time and space complexity

Let K be the number of purchases and `H=min(D,max(p)-min(c))`.

| Method | Time | Additional space |
| --- | --- | --- |
| Enumerate and sort all costs | O(N^2 log(N+1)) | O(N^2) |
| Merge rows with a min-heap | O(N log(N+1)+K log(N+1)) | O(N) |
| Threshold search with two pointers | O(N log(N+1)+N log(H+2)) | O(N) |

In the heap method, sorting coupons costs O(N log(N+1)). Initial heap
construction is O(N), and each purchase performs one pop and at most one
push on a heap of at most N entries. Because costs are positive integers,
`K<=min(N*N,D)`. The method never stores the full price matrix.

In the threshold method, sorting the two arrays costs O(N log(N+1)), and
prefix-sum construction costs O(N). Each check advances i and j at most N
times, so it costs O(N). Binary search uses O(log(H+2)) checks; one final
check recovers the exact affordable sum and count. All arrays, copies, prefix
sums, and the heap occupy linear space. The implementation does not recurse.

## 4.4 What the experiments show

The unit-cost cases separate the amount of output from the amount of work.
The heap must remove one entry per purchase, even when all costs are equal.
For N=100000 it performs one million purchases and takes 57.417 ms. The
threshold method counts them in groups and takes 1.470 ms on the same input.
Its search range is especially small here because the maximum pair cost is 1.

The threshold method is not faster on every input. On the unaffordable case,
the heap takes 1.542 ms compared with 2.979 ms for the threshold method.
The heap stops immediately after construction. On uniform-100000, the two
methods take 8.895 ms and 7.980 ms, respectively, with only 48355
purchases. Sorting, repeated threshold scans, and heap operations contribute
differently on these inputs. Early exits shorten threshold checks too, so
measured work need not reach the worst-case upper bound. The smallest
all-affordable case is too short for stable timing comparisons. Any result
rounded to zero is marked unresolved rather than treated as zero work.

We choose the threshold method for the answer program because its bound
does not depend on enumerating K individual purchases. The heap version is
a useful simpler interpretation of the greedy rule and a practical alternative
when few pairs are bought. Neither method needs a quadratic allocation.

## 4.5 Common implementation errors

Using a coupon only once in total solves a different problem. Allowing a
pair to repeat indefinitely also solves a different problem. Both errors
are exposed by the fixed tests. Converting prices or coupons to a set loses
distinct pairs with equal values and fails the duplicate tests.

Another error is buying only whole threshold groups. In the sample, all
groups through price 5 contain seven purchases, but one additional price-6
pair fits. Handling the partial final group is necessary for both objectives.
Finally, checking only whether a count is correct is insufficient: the
remaining balance must also match the minimum-expense prefix.

## 4.6 Further possible improvements

Repeated item prices and coupon values could be compressed into value-frequency
pairs. A weighted prefix sum would retain multiplicities while reducing the
number of values scanned on duplicate-heavy inputs. This requires preserving
the number of distinct indexed pairs at each cost; replacing an array by an
unweighted set would be incorrect. We have not implemented or measured this
variant. For very short benchmark cases, timing a batch of repeated solves
would also provide a more stable estimate than timing one solve at a time.

# Appendix A: Reproduction

Run the following commands from the repository root:

```sh
g++ -O2 -std=c++11 -Wall -Wextra -Wpedantic code/shopping.cpp -o shopping
./shopping < data/sample.in
python tools/run_tests.py
```

The first run prints `8 2`. The test script creates executables under
`tmp/build/`, checks all fixed input/output cases, and records the correctness
log, regression table, benchmark measurements, environment, and source hashes
under `results/`. Build products are excluded from version control. Python 3
and the compiler are sufficient to reproduce the experiments; no Python
third-party package is required for testing.

Problem source: [ADS2026 - Project 5, Pintia](https://pintia.cn/problem-sets/2099540548214190080/exam/problems/type/8?problemSetProblemId=2099540548226772992).

# Appendix B: Source Code

The following listings are copied from the tested source files. The separate
`selftest.cpp` and `benchmark.cpp` programs are supplied in `code/`.





## B.1 shopping.h

```cpp
#ifndef SHOPPING_H
#define SHOPPING_H

#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

typedef long long ll; // Row sums and the number of pairs can exceed a 32-bit integer.

struct Answer
{
    ll count,left; // Keep both objectives together so tests cannot ignore the remaining balance.
    Answer(ll count=0,ll left=0):count(count),left(left)
    {
    }
    bool operator==(const Answer& other) const
    {
        return count==other.count&&left==other.left; // Equal counts alone do not establish optimality.
    }
};

// Count and sum all pairs whose discounted price is at most limit.
// Both arrays are sorted increasingly. The first eligible coupon never moves back.
// Stop as soon as the sum exceeds the budget, before large totals can overflow.
inline bool affordable(const std::vector<ll>& price,const std::vector<ll>& coupon,
                       const std::vector<ll>& prefix,ll limit,ll money,
                       ll& count,ll& sum)
{
    int n=static_cast<int>(price.size()),j=0; // j is shared across rows, giving a linear scan.
    count=0; // A successful check must return the complete count for this threshold.
    sum=0; // Partial sums are discarded if the budget test fails.
    for(int i=0;i<n;i++) // Increasing prices make the first eligible coupon move only forward.
    {
        while(j<n&&price[i]-coupon[j]>limit) j++; // Equality is eligible, including duplicate costs.
        ll number=n-j; // Every remaining coupon forms a different usable pair with this item.
        ll cost=price[i]*number-(prefix[n]-prefix[j]); // Sum a whole suffix without enumerating pairs.
        if(cost>money-sum) return false; // Compare before addition to avoid an overflowing total.
        count+=number; // Count multiplicities rather than distinct numeric prices.
        sum+=cost; // After the guard, sum remains between zero and the budget.
    }
    return true; // Only successful checks expose complete count and sum values to the caller.
}

// Binary search the largest integer price limit for which all eligible pairs fit.
// Equal prices are separate purchases: indices, rather than values, identify pairs.
inline Answer thresholdSolve(std::vector<ll> price,std::vector<ll> coupon,ll money)
{
    std::sort(price.begin(),price.end()); // Sorting changes order, not the available pair identities.
    std::sort(coupon.begin(),coupon.end()); // Ascending coupons make eligible values a suffix.
    int n=static_cast<int>(price.size());
    std::vector<ll> prefix(n+1,0); // prefix[k] includes exactly the first k coupon entries.
    for(int i=0;i<n;i++) prefix[i+1]=prefix[i]+coupon[i]; // Retain repeated coupon values.
    ll low=0,high=std::min(money,price.back()-coupon.front()); // Costs above money cannot be bought.
    ll count=0,sum=0; // These outputs are meaningful only when affordable returns true.
    while(low<high) // Invariant: low is feasible and the greatest feasible limit is at most high.
    {
        ll mid=low+(high-low+1)/2; // Round upward so a two-value interval always shrinks.
        if(affordable(price,coupon,prefix,mid,money,count,sum)) low=mid; // Keep feasible limits.
        else high=mid-1; // Positive costs make every larger threshold infeasible as well.
    }
    affordable(price,coupon,prefix,low,money,count,sum); // Recover exact totals after failed checks.
    ll left=money-sum; // All pairs of price at most low have now been paid for.
    // If any pair is still affordable, its price must be low+1. Otherwise the
    // whole next price group would fit, contradicting maximality of low.
    ll extra=std::min(1LL*n*n-count,left/(low+1)); // The pair cap also handles buying everything.
    return Answer(count+extra,left-extra*(low+1)); // Minimum expense maximizes the final balance.
}

struct Entry
{
    ll cost; // The only primary ordering key is the discounted purchase price.
    int row,column; // Indices identify a pair even when many entries have equal values.
    Entry(ll cost,int row,int column):cost(cost),row(row),column(column)
    {
    }
    bool operator>(const Entry& other) const
    {
        if(cost!=other.cost) return cost>other.cost;
        if(row!=other.row) return row>other.row; // Deterministic tie-breaking does not change cost.
        return column>other.column;
    }
};

// Merge N sorted rows without constructing the N*N price matrix.
// Coupon order is decreasing, so each row's discounted prices are increasing.
inline Answer heapSolve(std::vector<ll> price,std::vector<ll> coupon,ll money)
{
    std::sort(coupon.begin(),coupon.end(),std::greater<ll>()); // Best coupon comes first in each row.
    int n=static_cast<int>(price.size());
    std::vector<Entry> first;
    first.reserve(n); // Initial storage remains linear even though there are N*N possible pairs.
    for(int i=0;i<n;i++) first.push_back(Entry(price[i]-coupon[0],i,0)); // Expose each row's minimum.
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry> > heap(
        std::greater<Entry>(),std::move(first)); // Build the initial heap from the complete range.
    ll count=0; // Each successful removal represents one purchase of one distinct pair.
    while(!heap.empty()&&heap.top().cost<=money) // If the minimum is too expensive, every pair is.
    {
        Entry now=heap.top(); // Copy indices before removing the heap entry that stores them.
        heap.pop();
        money-=now.cost; // The loop condition ensures that the balance stays nonnegative.
        count++;
        int next=now.column+1; // Only the consumed row needs a new candidate.
        if(next<n) heap.push(Entry(price[now.row]-coupon[next],now.row,next)); // Never reuse a column.
    }
    return Answer(count,money);
}

#endif
```


## B.2 shopping.cpp

```cpp
#include <iostream>
#include "shopping.h" // Both solvers share a result containing count and remaining money.

int main()
{
    std::ios::sync_with_stdio(false); // Large inputs need buffered C++ streams without C-stream syncing.
    std::cin.tie(nullptr); // This batch program has no prompts that need an automatic flush.
    int n;
    ll money; // Use the same arithmetic type as row totals inside the solver.
    if(!(std::cin>>n>>money)) return 0; // The first line is one case, not a test-case count.
    std::vector<ll> price(n),coupon(n); // Keep duplicate values as separate indexed entries.
    for(int i=0;i<n;i++) std::cin>>price[i]; // The statement gives prices before coupons.
    for(int i=0;i<n;i++) std::cin>>coupon[i]; // No coupon is consumed globally by one purchase.
    Answer ans=thresholdSolve(price,coupon,money); // Batch equal costs instead of enumerating N*N pairs.
    std::cout<<ans.count<<' '<<ans.left<<'\n'; // Match the required single-line output exactly.
    return 0;
}
```


# References

[1] Yue Chen, *Shopping With Coupons*, ADS2026 - Project 5, Pintia,
[problem statement](https://pintia.cn/problem-sets/2099540548214190080/exam/problems/type/8?problemSetProblemId=2099540548226772992).

[2] zlccx, *ADS Project 2: Shortest Path Algorithm with Heaps*,
[project repository](https://github.com/zlccx/ads26_pj2). Used as the reference
for directory organization and the four-chapter report structure.

# Author List

The following allocation assigns responsibility for final review and submission.
It does not certify that an individual has already completed that review.

| Author | Assigned responsibility | Share |
| --- | --- | --- |
| Lichen Zhang | Algorithm specification and correctness review; check the pair model and heap invariant. | 35% |
| Xiecheng Tan | Test-case and complexity review; check expected results, measurement procedure, and time/space bounds. | 35% |
| Qingkai Zhang | Implementation integration, reproducibility checks, English report, and repository preparation. | 30% |

# Declaration and Signatures

AI assistance was used for implementation, automated testing, and English
drafting. The authors must personally review the final files and confirm
the independent-effort declaration required by the course before submission.
No author signature or certification of independent effort is supplied on
anyone's behalf in this document.

Lichen Zhang: ____________________  Date: ____________________

Xiecheng Tan: ____________________  Date: ____________________

Qingkai Zhang: ____________________  Date: ____________________
