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
