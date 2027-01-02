#include "grid/Model.h"
#include <chrono>
#include <iostream>
#include <windows.h>
#include <psapi.h>

using namespace en::grid;
static PROCESS_MEMORY_COUNTERS memory() {
    PROCESS_MEMORY_COUNTERS m{};
    if (!GetProcessMemoryInfo(GetCurrentProcess(),&m,sizeof(m))) std::exit(2);
    return m;
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    const auto n = std::stoull(argv[1]);
    auto c = resolve(ProjectSettings::fresh(),Declaration::inherited()).context.value();
    SurfaceResult surface{"surface","level",{}, {}, {"synthetic",0,true}};
    auto& records = surface.records;
    const auto before = memory();
    using Clock = std::chrono::steady_clock;
    const auto begin = Clock::now();
    records.reserve(n);
    for (std::size_t i=0; i<n; ++i) {
        Candidate item{{{"project","scene","surface"},{static_cast<std::int64_t>(i),0},c}};
        item.existence = Existence::Candidate;
        item.horizontal = Horizontal{static_cast<double>(i)+.5,.5};
        item.nominalArea = 1.;
        item.supportArea = item.coverageOverNominal = .75;
        records.push_back(std::move(item));
    }
    const auto built = Clock::now();
    double checksum = 0;
    for (const auto& item : records) checksum += known(item.horizontal)->x + *known(item.supportArea);
    const auto scanned = Clock::now();
    const auto after = memory();
    using Us = std::chrono::duration<double,std::micro>;
    std::cout.precision(15);
    std::cout << n << ',' << Us(built-begin).count() << ',' << Us(scanned-built).count()
              << ',' << records.capacity()*sizeof(Candidate) << ',' << before.WorkingSetSize
              << ',' << after.WorkingSetSize << ',' << after.PeakWorkingSetSize << ',' << checksum << '\n';
    return checksum == .5*n*n + .75*n ? 0 : 3;
}
