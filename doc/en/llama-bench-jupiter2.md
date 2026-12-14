**English** | [日本語](../ja/llama-bench-jupiter2.md)

<a id="jupiter2llama-benchのビルド実行手順"></a>

# Jupiter2: How to build and execute llama-bench

Created: 2026-11-10 (JST). Targets are Mik-V Jupiter2 / SpacemiT K3, Bianbu / Ubuntu, Windows 64-bit Linux.

Defining 8 or 1 core of X100 with standard CPU/ sqv route.
**MPI is not required**MPICH and OpenBLAS are not required for HPL.
This procedure is a comparison standard for IME-specific matrix operations, not the nominated 60 TOPS.

<a id="1-前提と作業場所"></a>

## 1. Premises and Workplaces

The following command is executed in bash. You can set the source build and about 2.1 GB model.
Use a working directory with enough space. No need to be ne in this repository.

```bash
sudo apt update
sudo apt install -y git cmake build-essential curl libcurl4-openssl-dev libssl-dev util-linux

uname -m
gcc --version | head -1
g++ --version | head -1
cmake --version | head -1
lscpu -e=CPU,ONLINE,MAXMHZ
grep -E 'processor|model name|isa' /proc/cpuinfo
```

Jupiter2 `uname -m`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`riscv64`. . . . .
GCC / G++ uses the same generation of sintered V 1.0 intrinsic. GCC 15 or later is recommended.
If the static V intrinsic is not defined in the old compiler, first update the compiler and binutils.

In the actual machine record saved in this repository, Linux CPU number 0–7 is X100, 8–15 is A100.
In the environment where the CPU number is different, check the output above and then `taskset` change the specification.

<a id="2-llamacppを取得し版を固定する"></a>

## 2. Get llama.cpp and fix the version

Use the upstream commits you have confirmed at the time of the investigation. Even if you update and compare later, you may use the same commit in comparison.

```bash
git clone --depth 1 https://github.com/ggml-org/llama.cpp.git
cd llama.cpp

git fetch --depth 1 origin 3b4d6ab3f79651935fba1dd93732f29022a7f5f5
git checkout --detach 3b4d6ab3f79651935fba1dd93732f29022a7f5f5

mkdir -p results models
git rev-parse HEAD | tee results/llama-commit.txt
```

Unless otherwise specified `llama.cpp/` to the current directory.

<a id="3-jupiter2用のcpu--rvv版をビルドする"></a>

## 3. Build CPU/ sv version for Jupiter2

```bash
set -o pipefail

taskset -c 0-7 cmake -S . -B build-x100 \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
  -DGGML_NATIVE=OFF \
  -DGGML_CPU_ALL_VARIANTS=OFF \
  -DGGML_RVV=ON \
  -DGGML_RV_ZFH=ON \
  -DGGML_RV_ZVFH=ON \
  -DGGML_RV_ZICBOP=OFF \
  -DGGML_RV_ZIHINTPAUSE=ON \
  -DGGML_RV_ZVFBFWMA=OFF \
  -DGGML_XTHEADVECTOR=OFF \
  -DGGML_CPU_RISCV64_SPACEMIT=OFF \
  -DGGML_OPENMP=OFF \
  -DGGML_BLAS=OFF \
  -DGGML_CUDA=OFF \
  -DGGML_VULKAN=OFF \
  -DLLAMA_BUILD_TESTS=OFF \
  -DLLAMA_BUILD_EXAMPLES=OFF \
  -DLLAMA_BUILD_SERVER=OFF \
  -DLLAMA_BUILD_TOOLS=ON \
  2>&1 | tee results/configure-x100.log

taskset -c 0-7 cmake --build build-x100 --target llama-bench -j4 \
  2>&1 | tee results/build-x100.log

./build-x100/bin/llama-bench --help > results/llama-bench-help.txt
cp build-x100/CMakeCache.txt results/CMakeCache-x100.txt
```

<a id="設定の意味"></a>

### Definition of Settings

| Configure | s |
|---|---|
| `GGML_RVV=ON` | CPU kernel of standard sqv 1.0 |
| `GGML_NATIVE=OFF` | Detects the reproduction of the extension for the src-v. |
| `GGML_RV_ZFH/ZVFH=ON` | X100 semi-precision scalar/vector extension |
| `GGML_RV_ZICBOP=OFF` | No additional prefetch extensions are required for standard measurement |
| `GGML_CPU_RISCV64_SPACEMIT=OFF` | Defining SpacemiT IME implementation in CPU |
| `GGML_OPENMP=OFF` | Adds additional OpenMP routes. ggml own thread pool is available |
| `GGML_BLAS=OFF` | No external BLAS |
| `GGML_CUDA/VULKAN=OFF` | GPU backend |

In the above-current source, RSC-V,`GGML_RVV` RECRUIT `-march` assemble.
,`GGML_NATIVE` Please do not judge the use of the CVV by ON/OFF.
`build-x100/compile_commands.json` But actually `-march`. . .

executable file `build-x100/bin/llama-bench`. .
First, use it in the build tree. Copy only the executable file to another environment,
You may not be able to search for shared libraries or support CPU instruction.

<a id="4-比較用ggufモデルを取得する"></a>

## 4. Get GGUF model for comparison

Qwen Official Qwen2.5-3B-Instruct, as an example `Q4_K_M`..
Use the same model, quantiization, and files on all machines.

The following URL is the URL that the model side revision was fixed. At the time of acquisition, model API was 2,104,932,768 bytes.

```bash
curl --fail --location --retry 3 \
  'https://huggingface.co/Qwen/Qwen2.5-3B-Instruct-GGUF/resolve/7dabda4d13d513e3e842b20f0d435c732f172cbe/qwen2.5-3b-instruct-q4_k_m.gguf' \
  -o models/qwen2.5-3b-instruct-q4_k_m.gguf

printf '%s  %s\n' \
  '626b4a6678b86442240e33df819e00132d3ba7dddfe1cdc4fbb18e0a9615c62d' \
  'models/qwen2.5-3b-instruct-q4_k_m.gguf' | sha256sum --check

sha256sum models/qwen2.5-3b-instruct-q4_k_m.gguf \
  > results/model-sha256.txt
```

If you already have GGUF, you can omit the download and then `-m` to replace the file.
Safetensors and original learning weights are `-m` can not be specified.

<a id="5-x100の8コアで実行する"></a>

## 5. Run on X100 8 cores

```bash
set -o pipefail

taskset -c 0-7 ./build-x100/bin/llama-bench \
  -m models/qwen2.5-3b-instruct-q4_k_m.gguf \
  -ngl 0 \
  -t 8 \
  -p 512 \
  -n 128 \
  -b 512 \
  -ub 512 \
  -ctk f16 \
  -ctv f16 \
  -fa off \
  -r 5 \
  2>&1 | tee results/llama-bench-x100-8core.log
```

| arrow | RECRUIT |
|---|---|
| `taskset -c 0-7` | Limits to the X100 CPU set from the start of the process. Child thread inherits the set |
| `-ngl 0` | GPU to layer offload |
| `-t 8` | Fixed number of threads for calculation to 8 |
| `-p 512` | Prompt processing is measured with 512 s |
| `-n 128` | Text generation is measured with 128 s |
| `-b 512 -ub 512` | logical b: Fix micro b: |
| `-ctk f16 -ctv f16` | Fixed data type of KV cache |
| `-fa off` | Flash attention |
| `-r 5` | Repeat each test 5 times |

The default warmup is used as it is enabled.`--no-warmup` Don't add.

<a id="結果の読み方"></a>

### How to read results

- **`pp512`**:prompt processing tokens/s. This is a measurement that is easy to perform and concurrent.
- **`tg128`**:text generation tokens/s. It is also highly affected by memory performance, such as reading model weights.
- Both are high speed.`-r 5` The output is average and standard devrection, and JSON includes the value of each time.
- `-p 512 -n 128` is an independent test of pp and tg. It does not represent the delay of the entire conversation response after processing 512-token prompt.
- llama-bench is a speed measurement. It is not a quality evaluation of the generated sentence or a validation equivalent to the residual check of HPL.

<a id="6-x100の単一コアで実行する"></a>

## 6. Run on X100 single core

In the core unit comparison with Cortex-A76, the same model and the same argument set the number of threads to 1 and the CPU is fixed to only one.

```bash
set -o pipefail

taskset -c 0 ./build-x100/bin/llama-bench \
  -m models/qwen2.5-3b-instruct-q4_k_m.gguf \
  -ngl 0 -t 1 -p 512 -n 128 \
  -b 512 -ub 512 -ctk f16 -ctv f16 -fa off -r 5 \
  2>&1 | tee results/llama-bench-x100-1core.log
```

Do not split 8 cores of the tokens/s into 8 and handle them as a single core performance.
This comparison includes the difference between the implementation, cache, memory and quantiated kernel of 'V/NEON'.
It is not a measurement of pure scalar core performance, except vector calculation.

<a id="7-json形式で保存する"></a>

## 7. Save as JSON format

For comparison between models and Excel import, you can save standard output to JSON and standard error to separate log.

```bash
taskset -c 0-7 ./build-x100/bin/llama-bench \
  -m models/qwen2.5-3b-instruct-q4_k_m.gguf \
  -ngl 0 -t 8 -p 512 -n 128 \
  -b 512 -ub 512 -ctk f16 -ctv f16 -fa off -r 5 \
  -o json \
  > results/llama-bench-x100-8core.json \
  2> results/llama-bench-x100-8core.stderr.log

python3 -m json.tool results/llama-bench-x100-8core.json >/dev/null
```

If you need CSV `-o csv` and output destination `.csv` Change to
JSON / CSV stdout `2>&1` Do not mix the error output.

<a id="8-測定条件を保存する"></a>

## 8. Save measurement conditions

In addition to the model hash, commit, CMakeCache, configure/build log, the OS, CPU, and frequency conditions are measured.

```bash
{
  date -Iseconds
  uname -a
  git rev-parse HEAD
  gcc --version | head -1
  g++ --version | head -1
  cmake --version | head -1
  lscpu
  free -h
  for policy in /sys/devices/system/cpu/cpufreq/policy0 /sys/devices/system/cpu/cpufreq/policy8; do
    if [ -d "$policy" ]; then
      printf '\n%s\n' "$policy"
      cat "$policy/scaling_governor"
      cat "$policy/scaling_cur_freq"
      cat "$policy/scaling_max_freq"
    fi
  done
} > results/environment.txt
```

CPU0's policy is X100.
Measures frequency, temperature, and cooling conditions before and after execution, and stops other heavy processing.
This procedure does not automatically change governor or system settings.

<a id="9-raspberry-pi-5との比較"></a>

## 9. と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と と

64-bit OS (Pi side)`uname -m`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`aarch64`).
Prepare the same GGUF as the same llama.cpp commit and build it for Arm on Pi.
The executable file for Jupiter2 is not moved in Pi.

Pi `llama.cpp/` Use the following configuration:

```bash
cmake -S . -B build-pi5 \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
  -DGGML_NATIVE=ON \
  -DGGML_CPU_KLEIDIAI=OFF \
  -DGGML_OPENMP=OFF \
  -DGGML_BLAS=OFF \
  -DGGML_CUDA=OFF \
  -DGGML_VULKAN=OFF \
  -DLLAMA_BUILD_TESTS=OFF \
  -DLLAMA_BUILD_EXAMPLES=OFF \
  -DLLAMA_BUILD_SERVER=OFF \
  -DLLAMA_BUILD_TOOLS=ON

cmake --build build-pi5 --target llama-bench -j4

taskset -c 0 ./build-pi5/bin/llama-bench \
  -m models/qwen2.5-3b-instruct-q4_k_m.gguf \
  -ngl 0 -t 1 -p 512 -n 128 \
  -b 512 -ub 512 -ctk f16 -ctv f16 -fa off -r 5
```

X100 1 core and Cortex-A76 1 core are the standard maximum frequency of both machines 2.4 GHz, but the
Check the actual operating frequency and throttling.
The Pi side uses the native detection of Arm and the additional KleidiAI route is disabled.

Compare the whole machine with Jupiter2 `taskset -c 0-7 ... -t 8`、
Pi 5 `taskset -c 0-3 ... -t 4` and it is a separate table from a single core comparison.

| Condition to be aligned | RECRUIT |
|---|---|
| llama.cpp | Same commit above |
| Model | Qwen2.5-3B-Instruct Q4_K_M, identical SHA-256 |
| tokens | pp512 / tg128 |
| batch | b=512 / ub=512 |
| KV cache / flash attention | f16 / f16、off |
| RECRUIT | r=5、warmup |
| Core | t=1, fixed to CPU with taskset |

<a id="10-a100--imeは別の測定とする"></a>

## 10. A100/IME is another measurement

A100 is VLEN=1024, X100 is VLEN=256.
Leave this procedure `taskset -c 8-15` s `0-15` I do not guarantee that I am allowed to change.
We design kernel VLEN assumption, CPU detection, core movement, and backend after confirming the actual use.

To the upstream confirmed `GGML_CPU_RISCV64_SPACEMIT` IME1/IME2 command detection is available,
Measurement using the nominated 60 TOPS is not established only by IME method.
The corresponding compiler, instruction, execution core, model quantiization, execution log are arranged, and it is recorded separately from CPU / CVV standard.

<a id="11-よくある問題"></a>

## 11. Common problems

| SYMPTOM | Check |
|---|---|
| sv intrinsic `-march` Error | gcc/g++/binutils version, check the actual csss of the build log. Recommended GCC 15 or later |
| `Illegal instruction` | Check the radar, CPU number, and backend. Fixed from the start of X100 and reconfigure in the new build directory |
| No Models | GGUF path and SHA-256. Does not save HTTP error body as a model? |
| 'Killed / OOM' | `-j2` reduces to the like. Do not perform build and measurement simultaneously |
| Upon execution `.so` Not Found | Run from the build tree. Copy only the main body to another folder. |
| JSON cannot be analyzed | Save stdout and stderr separately. First check the exit code and stderr. |
| `GGML_*` is warned that | check commit. If you change to another version, read CMake and help for that version |

<a id="12-確認範囲と出典"></a>

## 12. Scope and Source

In this book, we confirmed the upstream CMake setting, llama-bench arguments and output specifications, model API revision, file name, size, SHA-256.
The actual build, model acquisition and reasoning of Jupiter2, and the measurement of the tokens/s are not carried out at the time of the creation of this book.
The actual measurement and validation results of the HPL in this repository are not used as a result of llama-bench validation.

- [llama.cpp build documentation](https://github.com/ggml-org/llama.cpp/blob/3b4d6ab3f79651935fba1dd93732f29022a7f5f5/docs/build.md)
- [llama-bench-me(Fixed commit)](https://github.com/ggml-org/llama.cpp/blob/3b4d6ab3f79651935fba1dd93732f29022a7f5f5/tools/llama-bench/README.md)
- [CPU CMake for Windows SC-V (fixed commit)](https://github.com/ggml-org/llama.cpp/blob/3b4d6ab3f79651935fba1dd93732f29022a7f5f5/ggml/src/ggml-cpu/CMakeLists.txt)
- [ggml, ''option', etc.](https://github.com/ggml-org/llama.cpp/blob/3b4d6ab3f79651935fba1dd93732f29022a7f5f5/ggml/CMakeLists.txt)
- [SpacemiT IME instruction detection (fixed commit)](https://github.com/ggml-org/llama.cpp/blob/3b4d6ab3f79651935fba1dd93732f29022a7f5f5/ggml/src/ggml-cpu/cmake/FindSMTIME.cmake)
- [Qwen official GGUF repository](https://huggingface.co/Qwen/Qwen2.5-3B-Instruct-GGUF/tree/7dabda4d13d513e3e842b20f0d435c732f172cbe)
- [Model File Information API](https://huggingface.co/api/models/Qwen/Qwen2.5-3B-Instruct-GGUF/revision/7dabda4d13d513e3e842b20f0d435c732f172cbe?blobs=true)
- [Jupiter2](../../hardware/jupiter2/jupiter2-hardware-compatibility.md)
