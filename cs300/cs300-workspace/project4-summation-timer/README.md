# Project 4 — Summation Timer

`OneToNSumCalculator` provides three static methods for summing 1 through `n`: `sumLinear()` (O(n)), `sumQuadratic()` (O(n²)), and `sumConstant()` (O(1)). They return `long long`, reject nonpositive inputs with `std::invalid_argument`, and guard against overflow.

## Build and run (Debug)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Run `summation_timer` from the project folder, passing `results/timing_results.csv` as its optional output path:

- Linux: `./build/summation_timer results/timing_results.csv`
- Windows / MinGW: `./build/summation_timer.exe results/timing_results.csv`
- Windows / Visual Studio: `./build/Debug/summation_timer.exe results/timing_results.csv`

Enter `maxN = 1000` and `increment = 20`. The program times each method **five times per input** and writes the **median nanoseconds** and corresponding sums to the specified CSV.

## Experiment

I used maxN = 1000 and increment = 20 to collect 50 data points. The results generally match the expected O(1), O(n), and O(n²) growth patterns. Some timing spikes are likely caused by system activity. The constant-time measurements are often 0 ns due to timer resolution, so these values are displayed as 1 ns on the log-log plot only. Both PNG plots were generated from the measured CSV data using Python Matplotlib.

**Parameter choice:** `maxN = 1000` and `increment = 20` produce 50 measurements (from `n = 1` to `981`), providing a clear trend while keeping the quadratic tests practical in Debug mode.

**Observed growth:** The constant-time curve stays roughly flat, the linear-time curve rises approximately proportionally to `n`, and the quadratic-time curve rises fastest. The linear plot makes the quadratic growth most visible; the log-log plot separates the three trends. Some jitter is expected for short timings.

## How the PNG plots were generated

`plot_results.py` reads the actual timing medians from `results/timing_results.csv` and uses Python Matplotlib to create `timing_linear.png` (linear axes) and `timing_loglog.png` (log-log axes). To reproduce both images, run `python plot_results.py results/timing_results.csv` (requires Matplotlib). The CSV and PNG files are saved in `results/`.
