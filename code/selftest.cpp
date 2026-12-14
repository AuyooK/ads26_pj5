#include <cstdio>
#include <cstdlib>
#include <random>
#include "shopping.h"

// Independent reference: enumerate and sort every pair, then buy the prefix.
Answer reference(const std::vector<ll>& price,const std::vector<ll>& coupon,ll money)
{
    std::vector<ll> costs; // Quadratic storage is acceptable only in this small-case reference.
    for(size_t i=0;i<price.size();i++)
        for(size_t j=0;j<coupon.size();j++) costs.push_back(price[i]-coupon[j]); // Enumerate pair identities.
    std::sort(costs.begin(),costs.end()); // Do not share either optimized method's traversal logic.
    ll count=0;
    for(size_t i=0;i<costs.size()&&costs[i]<=money;i++) // A failed next purchase ends the sorted prefix.
    {
        money-=costs[i]; // Preserve the exact balance, not just the number of purchases.
        count++;
    }
    return Answer(count,money);
}

void check(const std::vector<ll>& price,const std::vector<ll>& coupon,ll money,
           const Answer& expected,int id)
{
    Answer a=thresholdSolve(price,coupon,money),b=heapSolve(price,coupon,money); // Check both methods.
    if(!(a==expected)||!(b==expected)) // Both objective fields must match the independent answer.
    {
        std::fprintf(stderr,"Case %d failed: expected %lld %lld; threshold %lld %lld; heap %lld %lld\n",
                     id,expected.count,expected.left,a.count,a.left,b.count,b.left);
        std::exit(1); // Fail immediately with an identifier for the first counterexample.
    }
}

int main()
{
    int id=0;
    check({12,20,15,10},{9,6,8,7},30,Answer(8,2),++id); // Official example, deliberately unsorted.
    check({10},{3},6,Answer(0,6),++id); // No affordable pair.
    check({10},{3},7,Answer(1,0),++id); // Exact payment for the only pair.
    check({10},{3},100,Answer(1,93),++id); // Extra money must not permit reusing that pair.
    check({10,10,10},{9,9,9},5,Answer(5,0),++id); // A final price group can be partly consumed.
    check({10,10},{8,8},3,Answer(1,1),++id); // Equal costs may leave a nonzero remainder.
    check({5,6},{1,2},10,Answer(2,3),++id); // The next cost exceeds the remaining budget.
    check({5,6},{1,2},16,Answer(4,0),++id); // Stop after all four pairs, even if a threshold allows more.
    check({1000000000,1000000000},{1,999999999},1000000,Answer(2,999998),++id); // Wide input values.
    std::printf("Fixed cases: %d passed\n",id);
    std::mt19937 rng(20261214); // A fixed engine and seed make generated cases reproducible.
    int randomCases=12000;
    for(int test=0;test<randomCases;test++)
    {
        int n=1+rng()%24; // Keep explicit matrix enumeration small enough for thousands of checks.
        std::vector<ll> price(n),coupon(n);
        for(int i=0;i<n;i++) coupon[i]=1+rng()%30; // Repeats exercise pair multiplicity.
        for(int i=0;i<n;i++) price[i]=31+rng()%50; // Every generated price exceeds every coupon.
        ll money=rng()%25000; // Includes budgets below the cheapest cost and above the full sum.
        check(price,coupon,money,reference(price,coupon,money),++id);
    }
    std::printf("Random cases: %d passed (seed 20261214)\n",randomCases);
    int exhaustive=0; // Exhaust all ordered arrays in the chosen small value ranges.
    for(int p1=4;p1<=7;p1++) for(int p2=4;p2<=7;p2++)
        for(int c1=1;c1<=3;c1++) for(int c2=1;c2<=3;c2++)
            for(int money=0;money<=30;money++)
            {
                std::vector<ll> p={p1,p2},c={c1,c2};
                check(p,c,money,reference(p,c,money),++id);
                exhaustive++;
            }
    std::printf("Exhaustive two-item cases: %d passed\n",exhaustive);
    std::vector<ll> price(100000,1000000000),coupon(100000,1);
    check(price,coupon,1000000,Answer(0,1000000),++id); // Large row totals must not overflow.
    std::fill(coupon.begin(),coupon.end(),999999999);
    check(price,coupon,1000000,Answer(1000000,0),++id); // A million valid pairs without a matrix allocation.
    // This also checks a purchase count larger than a signed 32-bit integer.
    price.assign(100000,2);
    coupon.assign(100000,1);
    Answer large=thresholdSolve(price,coupon,10000000000LL); // Extended-budget robustness, not a stated limit.
    if(!(large==Answer(10000000000LL,0))) return 1;
    std::printf("Large boundary cases: 3 passed (the last extends the stated budget)\n");
    std::printf("All %d tests passed\n",id+1);
    return 0;
}
