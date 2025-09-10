#pragma warning(disable : 4324)

#include <iostream>
#include "../submodules/fork_union/include/fork_union.hpp"

//doesn't seem to be necessary at this point
//#if JUCE_WINDOWS
//// this disables an annoying warning about structure alignment

//#endif

namespace fu = ashvardanian::fork_union;

alignas(fu::default_alignment_k) fu::basic_pool_t threadPool;

int main() {

    if (!threadPool.try_spawn (std::thread::hardware_concurrency ())) {
        std::fprintf (stderr, "Failed to fork the threads\n");
        assert (false);
    }

    for (;;)
    {
        threadPool.for_n (100, [&](fu::prong_t prong) noexcept
                          {
                              assert (threadPool.is_lock_free ());
                              std::cout << prong.task << std::endl;
                          });

        std::this_thread::sleep_for (std::chrono::seconds (5));
    }

    return 0;
}
