// latency_bench.cpp —— 分配器基准：吞吐 / 延迟分位 / 内存放大
//
// 设计要点见 BENCHMARK.md，这里只做三件事：
//   1) 吞吐：Mops/s（1 op = 一次 alloc + 一次 free 配对，墙钟时间，含预热）
//   2) 延迟：P50 / P99 / P999（单线程逐次打点，用 TSC 计时，纳秒级分辨率）
//   3) 内存放大：所有对象同时在世时的 RSS 增量
//
// 为什么不用 clock()：它是进程 CPU 时间，多线程下会累加，跨线程数不可比。
// 为什么不用 steady_clock 逐次打点：Windows 上 QPC 粒度约 100ns，
// 而一次小对象分配只要几十 ns，打出来一片 0。x86 上用 __rdtsc 才够细。
//
// 无第三方依赖。注意包含顺序：先标准库，最后再包含 ConcurrentAlloc.h —— 它会把
// <windows.h> 带进来，而 windows.h 的 min/max 宏会污染 <algorithm>。

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <thread>
#include <vector>

#include "ConcurrentAlloc.h"

#if defined(_WIN32)
#include <windows.h>
#include <psapi.h>
#else
#include <unistd.h>
#endif

#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#endif

using Clock = std::chrono::steady_clock;

// ---------------------------------------------------------------- 计时

static double gNsPerTick = 1.0;   // TSC tick -> ns

#if defined(_MSC_VER) || defined(__x86_64__) || defined(__i386__)
#define MP_HAVE_TSC 1
static inline uint64_t Rdtsc() { return __rdtsc(); }
#else
#define MP_HAVE_TSC 0
static inline uint64_t Rdtsc()
{
	return static_cast<uint64_t>(
		std::chrono::duration_cast<std::chrono::nanoseconds>(
			Clock::now().time_since_epoch()).count());
}
#endif

static void CalibrateTimer()
{
#if MP_HAVE_TSC
	auto wall0 = Clock::now();
	uint64_t t0 = Rdtsc();
	while (std::chrono::duration<double>(Clock::now() - wall0).count() < 0.05)
	{
	}
	uint64_t t1 = Rdtsc();
	double sec = std::chrono::duration<double>(Clock::now() - wall0).count();
	if (t1 > t0 && sec > 0.0)
		gNsPerTick = sec * 1e9 / static_cast<double>(t1 - t0);
#endif
}

static inline double TicksToNs(uint64_t d) { return static_cast<double>(d) * gNsPerTick; }

// ---------------------------------------------------------------- RSS

static double RssMB()
{
#if defined(_WIN32)
	PROCESS_MEMORY_COUNTERS pmc{};
	if (!GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
		return 0.0;
	return static_cast<double>(pmc.WorkingSetSize) / (1024.0 * 1024.0);
#else
	FILE* f = std::fopen("/proc/self/statm", "r");
	if (!f) return 0.0;
	unsigned long long total = 0, resident = 0;
	if (std::fscanf(f, "%llu %llu", &total, &resident) != 2) resident = 0;
	std::fclose(f);
	long page = sysconf(_SC_PAGESIZE);
	return static_cast<double>(resident) * static_cast<double>(page) / (1024.0 * 1024.0);
#endif
}

// ---------------------------------------------------------------- 被测对象

struct Allocator
{
	const char* name;
	void* (*alloc)(std::size_t);
	void   (*free)(void*);
};

static void* MallocAlloc(std::size_t n) { return std::malloc(n ? n : 1); }
static void  MallocFree(void* p) { std::free(p); }

// 与原有 Benchmark.cpp 保持一致的尺寸分布，方便和历史数据对齐
static inline std::size_t Sz(std::size_t i) { return (16 + i) % 8192 + 1; }

// ---------------------------------------------------------------- 吞吐

struct ThroughputResult
{
	double mops = 0.0;
	double peak_rss_mb = 0.0;
};

static ThroughputResult Throughput(const Allocator& a, int threads,
	std::size_t ops_per_thread, std::size_t rounds)
{
	ThroughputResult res;
	std::atomic<uint64_t> done{ 0 };
	std::atomic<double> peak{ 0.0 };
	double rss_before = RssMB();

	// 预热：先把同样规模的内存摸一遍，让首次触碰的缺页成本不进入计时
	{
		std::vector<void*> warm(ops_per_thread);
		for (std::size_t i = 0; i < ops_per_thread; ++i)
			warm[i] = a.alloc(Sz(i));
		for (void* p : warm)
			a.free(p);
	}

	std::vector<std::thread> ts;
	ts.reserve(static_cast<std::size_t>(threads));

	auto t0 = Clock::now();
	for (int t = 0; t < threads; ++t)
	{
		ts.emplace_back([&, a]() {
			std::vector<void*> v;
			v.reserve(ops_per_thread);
			for (std::size_t r = 0; r < rounds; ++r)
			{
				v.clear();
				for (std::size_t i = 0; i < ops_per_thread; ++i)
					v.push_back(a.alloc(Sz(i)));

				if (r == 0)
				{
					double cur = RssMB() - rss_before;
					double old = peak.load(std::memory_order_relaxed);
					while (cur > old && !peak.compare_exchange_weak(old, cur)) {}
				}

				for (void* p : v)
					a.free(p);
			}
			done += static_cast<uint64_t>(ops_per_thread * rounds);
		});
	}
	for (auto& th : ts)
		th.join();
	auto t1 = Clock::now();

	double sec = std::chrono::duration<double>(t1 - t0).count();
	res.mops = (sec > 0.0) ? static_cast<double>(done.load()) / sec / 1e6 : 0.0;
	res.peak_rss_mb = peak.load();
	return res;
}

// ---------------------------------------------------------------- 延迟

static double Pct(const std::vector<uint64_t>& sorted, double p)
{
	if (sorted.empty()) return 0.0;
	std::size_t idx = static_cast<std::size_t>(p * static_cast<double>(sorted.size() - 1));
	if (idx >= sorted.size()) idx = sorted.size() - 1;
	return static_cast<double>(sorted[idx]);
}

struct LatencyStat
{
	double mean_ns = 0.0;
	double p50 = 0.0;
	double p99 = 0.0;
	double p999 = 0.0;
};

static LatencyStat MeasureLatency(const Allocator& a, std::size_t n)
{
	// 预热
	{
		std::vector<void*> warm;
		warm.reserve(n);
		for (std::size_t i = 0; i < n; ++i)
			warm.push_back(a.alloc(Sz(i)));
		for (void* p : warm)
			a.free(p);
	}

	std::vector<uint64_t> sample;
	sample.reserve(n);
	std::vector<void*> live;
	live.reserve(n);

	for (std::size_t i = 0; i < n; ++i)
	{
		uint64_t begin = Rdtsc();
		void* p = a.alloc(Sz(i));
		uint64_t end = Rdtsc();
		sample.push_back(end - begin);
		live.push_back(p);
	}
	for (void* p : live)
		a.free(p);

	std::sort(sample.begin(), sample.end());

	double sum = 0.0;
	for (uint64_t s : sample) sum += TicksToNs(s);

	LatencyStat st;
	st.mean_ns = sample.empty() ? 0.0 : sum / static_cast<double>(sample.size());
	st.p50 = TicksToNs(sample.empty() ? 0 : static_cast<uint64_t>(Pct(sample, 0.50)));
	st.p99 = TicksToNs(sample.empty() ? 0 : static_cast<uint64_t>(Pct(sample, 0.99)));
	st.p999 = TicksToNs(sample.empty() ? 0 : static_cast<uint64_t>(Pct(sample, 0.999)));
	return st;
}

// 计时器底噪：连续两次读取之间的最小粒度，P50 不可能比它更小
static double TimerFloorNs(std::size_t n)
{
	std::vector<uint64_t> d;
	d.reserve(n);
	for (std::size_t i = 0; i < n; ++i)
	{
		uint64_t b = Rdtsc();
		uint64_t e = Rdtsc();
		d.push_back(e - b);
	}
	std::sort(d.begin(), d.end());
	return TicksToNs(static_cast<uint64_t>(Pct(d, 0.50)));
}

// ---------------------------------------------------------------- main

int main(int argc, char** argv)
{
	std::setvbuf(stdout, nullptr, _IONBF, 0);   // 崩了也能看见进度
#if defined(_WIN32)
	SetConsoleOutputCP(CP_UTF8);   // 源码是 UTF-8，不改控制台代码页(936)会打出乱码
#endif

	std::size_t ops = (argc > 1) ? static_cast<std::size_t>(std::atoll(argv[1])) : 200000;
	std::size_t rounds = (argc > 2) ? static_cast<std::size_t>(std::atoll(argv[2])) : 3;
	if (ops < 1000) ops = 1000;
	if (rounds < 1) rounds = 1;

	CalibrateTimer();

	const Allocator allocs[2] = {
		{ "cruntime-malloc", MallocAlloc, MallocFree },
		{ "ConcurrentAlloc", ConcurrentAlloc, ConcurrentFree },
	};

	unsigned hw = std::thread::hardware_concurrency();
	std::vector<int> thread_counts;
	for (int c : { 1, 8, 16, 32 })
		if (c <= static_cast<int>(hw ? hw : 8)) thread_counts.push_back(c);
	if (thread_counts.empty()) thread_counts.push_back(1);

	std::printf("\n=== config ===\n");
	std::printf("ops/thread=%zu  rounds=%zu  hw_threads=%u  tsc_ns_per_tick=%.4f  timer_floor_p50=%.1f ns\n",
		ops, rounds, hw, gNsPerTick, TimerFloorNs(20000));
	std::printf("latency: %zu samples, single thread, one TSC read before/after each alloc\n\n", ops);

	std::printf("--- 吞吐与内存放大 ---\n");
	std::printf("%-16s %7s %10s %12s\n", "allocator", "threads", "Mops/s", "peakRSS(MB)");
	std::printf("%s\n", std::string(50, '-').c_str());

	for (const auto& a : allocs)
	{
		std::vector<ThroughputResult> row;
		for (int t : thread_counts)
			row.push_back(Throughput(a, t, ops, rounds));
		for (std::size_t i = 0; i < thread_counts.size(); ++i)
			std::printf("%-16s %7d %10.2f %12.1f\n",
				a.name, thread_counts[i], row[i].mops, row[i].peak_rss_mb);
		std::printf("\n");
	}

	std::printf("--- 延迟（单线程，ns） ---\n");
	std::printf("%-16s %10s %9s %9s %9s\n", "allocator", "mean", "P50", "P99", "P999");
	std::printf("%s\n", std::string(60, '-').c_str());
	for (const auto& a : allocs)
	{
		LatencyStat st = MeasureLatency(a, (ops < 200000) ? ops : 200000);
		std::printf("%-16s %10.1f %9.1f %9.1f %9.1f\n", a.name, st.mean_ns, st.p50, st.p99, st.p999);
	}

	std::printf("\npeakRSS = 每个线程同时持有 ops 个对象时的进程工作集增量；\n");
	std::printf("          该列随线程数放大，单线程行最干净。\n");
	return 0;
}
