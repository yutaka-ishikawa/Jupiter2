**English** | [日本語](../ja/llama-bench-4167-jupiter2.md)

<a id="jupiter2llamacpp-discussion-4167に合わせたベンチマーク"></a>

# Jupiter2: llama.cpp #4167

Created: 2026-11-10 (JST). Target: Mirk-V Jupiter2, 32 GiB, 64-bit Bianbu / Ubuntu Linux, bash.

[Discussion #4167](https://github.com/ggml-org/llama.cpp/discussions/4167)pp512 and tg128 are specified in Llama 2 7B, F16, Q8_0, Q4_0.
Jupiter2 runs on X100 CPU/ sv. Comparison with the Metal GPU result of Apple is a system thrust performance comparison. It is not a comparison that shows the superiority of the CPU core.

Existing[Qwen Procedures](llama-bench-jupiter2.md)The source version, model, bach, and Flash Attention setting differ.
Qwen models are not recycled and you can get the following 3 files.

<a id="1-比較条件"></a>

## 1. RECRUIT

| RECRUIT | RECRUIT |
|---|---|
| llama.cpp | `c1d0e7a004015f23bc0233470b747b596f29b264`(Discussion current specification) |
| Model | ggml-org/Llama-2-7B-GGUF、F16 / Q8_0 / Q4_0 |
| Input / Generation | `-p 512 -n 128` Independent 2 Test |
| Logic / Bach | `-b 2048 -ub 512`(specify default value of the specified version) |
| KV Cache | `-ctk f16 -ctv f16` |
| Flash Attention | `-fa auto`(Default value of the specified version. Actual selection refers to output) |
| Strike / Wait | `-r 5 --delay 30`,warmup |
| Jupiter2 | X100 CPU 0–7, 8 threads,`-ngl 0` |
| Apple | How to apply `-ngl 99` GPU. Check the number of threads and backend results. |

Old designated commits to the above `8e672ef` and separate commit posts. The comparison chart must always be the result.`build:`..
The difference between OS, compiler, backend, memory and cooling conditions remains even in the specified version.

<a id="2-依存パッケージとソース取得"></a>

## 2. Dependent Packages and Sources

The following is executed on the main body of Jupiter2. The working directory is optional, but it is separate from the existing llama.cpp.
Only models need about 22.75 GiB. Secure 30 GiB or more free space for source, build, log, and temporary files.
32 Load the model one by one in GiB memory. Stop other large processing and check whether or not the swap is used.

```bash
sudo apt update
sudo apt install -y git cmake build-essential curl python3 util-linux \
  libcurl4-openssl-dev libssl-dev

mkdir -p "$HOME/llama4167"
cd "$HOME/llama4167"
git clone --depth 1 https://github.com/ggml-org/llama.cpp.git src
cd src
git fetch --depth 1 origin c1d0e7a004015f23bc0233470b747b596f29b264
git checkout --detach c1d0e7a004015f23bc0233470b747b596f29b264
mkdir -p models results
uname -m
gcc --version
g++ --version
lscpu -e=CPU,ONLINE,MAXMHZ
```

RECRUIT `$HOME/llama4167/src` executing.`uname -m`:`riscv64`. . .
GroongaV 1.0 gcc/g++ and binutils are required for intrinsic. Recommended GCC 15 or later.
CPU 0–7 is X100 according to the actual machine record of this repository. Please change the CPU number for the environment where the placement is different.
A100 (14–15) and 16 cores are not eligible for this procedure.

<a id="3-x100向けビルドとビルド情報の保存"></a>

## 3. Saving build and build information for X100

The build directory of another commit is not recycled. It will be executed in a summary of the following:
`set -e`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`pipefail` If the build fails, it stops and passes the version and the binary value only if it succeeds.

```bash
(
set -euo pipefail
build_dir=build-4167-x100
mkdir -p results
{
  date -u --iso-8601=seconds
  git rev-parse HEAD
  gcc --version
  g++ --version
  cmake --version
  set -x
  taskset -c 0-7 cmake -S . -B "$build_dir" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DGGML_NATIVE=OFF -DGGML_CPU_ALL_VARIANTS=OFF \
    -DGGML_RVV=ON -DGGML_RV_ZFH=ON -DGGML_RV_ZVFH=ON \
    -DGGML_RV_ZICBOP=OFF -DGGML_RV_ZIHINTPAUSE=ON \
    -DGGML_RV_ZVFBFWMA=OFF -DGGML_XTHEADVECTOR=OFF \
    -DGGML_CPU_RISCV64_SPACEMIT=OFF \
    -DGGML_OPENMP=OFF -DGGML_BLAS=OFF \
    -DGGML_CUDA=OFF -DGGML_VULKAN=OFF \
    -DLLAMA_BUILD_TESTS=OFF -DLLAMA_BUILD_EXAMPLES=OFF \
    -DLLAMA_BUILD_SERVER=OFF -DLLAMA_BUILD_TOOLS=ON
  taskset -c 0-7 cmake --build "$build_dir" --target llama-bench -j4
  set +x
} 2>&1 | tee results/build-4167-x100.log

git rev-parse HEAD > "$build_dir/source-commit.txt"
sha256sum "$build_dir/bin/llama-bench" > "$build_dir/binary.sha256"
"$build_dir/bin/llama-bench" --help > results/llama-bench-4167-help.txt 2>&1
)
```

IME-based sampling.`GGML_NATIVE=OFF` However, the setting of the sampling such as the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling of the sampling is effective.
llama.cpp uses the same threaded parsing process even if you specify OpenMP.
Build `Killed`...`-j2` reduces the intrinsic error. Check the toolchain and the actual compilation flag.
Keep the build tree as copying only the executable file may be missing the shared library.

<a id="4-必要なモデルデータの取得"></a>

## 4. Getting the model data you need

The source is the same as the Discussion[ggml-org/Llama-2-7B-GGUF](https://huggingface.co/ggml-org/Llama-2-7B-GGUF). .
`-hf` In automatic acquisition, the version at the time of acquisition can change, so here we fix the source revision and verify SHA-256 after downloading.
Please check the model card you are using.

| File | Number of Bytes |
|---|---:|
| Llama-2-7B-F16.gguf | 13,478,105,632 |
| Llama-2-7B-Q8_0.gguf | 7,161,090,592 |
| Llama-2-7B-Q4_0.gguf | 3,792,015,904 |

```bash
(
set -euo pipefail
model_revision=89336df15f5c87d43a345a4830e4b6a97a0001b4
printf '%s\n' "$model_revision" > models/model-revision.txt
cat > models/SHA256SUMS <<'SUMS'
8f20162e86d65aa0f3b799e326149d6fe247eef2e2d0af5626e1942b8acb8851  Llama-2-7B-F16.gguf
62cfe8faf481dae6e84f01763fc84f1a5a4ffaaf4800a54f2ab81ea7128deae1  Llama-2-7B-Q8_0.gguf
1f85eb184e6a4e531e1419fe1a9c43dd4914ebadf4452c6b1f2cc829679fe8f4  Llama-2-7B-Q4_0.gguf
SUMS
for quant in F16 Q8_0 Q4_0; do
  file="Llama-2-7B-${quant}.gguf"
  url="https://huggingface.co/ggml-org/Llama-2-7B-GGUF/resolve/${model_revision}/${file}"
  printf '%s\n' "$url"
  curl --fail --location --retry 3 --continue-at - \
    --output "models/$file" "$url"
done
(cd models && sha256sum --check SHA256SUMS)
)
```

If the validation fails, it will not be measured and re-acquire the file. Do not replace it with another quantiization or BF16.
No input text or datasets are required. llama-bench is a synthetic measurement of speed and is not a test to evaluate response quality.

<a id="5-比較用ログを残す実行スクリプト"></a>

## 5. executable scripts that leave comparison log

Next block `run-4167.sh` Create a dedicated directory every time you run and not overwrite existing log.
The model’s sampling and environmental information are collected outside of the speed measurement.

```bash
cat > run-4167.sh <<'SCRIPT'
#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$(realpath -- "$0")")"
expected=c1d0e7a004015f23bc0233470b747b596f29b264
build_dir=build-4167-x100
cpus=${BENCH_CPUS:-0-7}
threads=${BENCH_THREADS:-8}
[[ $threads =~ ^[1-9][0-9]*$ ]] || { echo 'Invalid BENCH_THREADS'; exit 2; }
run_dir=$(mktemp -d "results/4167-$(date -u +%Y%m%dT%H%M%SZ)-t${threads}-XXXXXX")
exec > >(tee "$run_dir/run.log") 2>&1
snapshot() {
  date -u --iso-8601=seconds
  free -h
  for f in /sys/devices/system/cpu/cpufreq/policy*/scaling_governor \
           /sys/devices/system/cpu/cpufreq/policy*/scaling_cur_freq \
           /sys/devices/system/cpu/cpufreq/policy*/scaling_max_freq \
           /sys/class/thermal/thermal_zone*/temp \
           /sys/class/thermal/thermal_zone*/type; do
    if [[ -r $f ]]; then printf '%s: ' "$f"; cat "$f"; fi
  done
}
finish() {
  status=$?
  trap - EXIT
  set +e
  echo '=== environment after ==='
  snapshot
  printf 'exit_status=%s\n' "$status"
  printf 'run_directory=%s\n' "$run_dir"
  exit "$status"
}
trap finish EXIT
printf 'reference=%s\n' 'https://github.com/ggml-org/llama.cpp/discussions/4167'
printf 'cpu_list=%s threads=%s\n' "$cpus" "$threads"
echo '=== environment before ==='
snapshot
uname -a
cat /etc/os-release
lscpu
cat /proc/cpuinfo
for f in /sys/firmware/devicetree/base/model; do
  if [[ -r $f ]]; then tr '\0' '\n' < "$f"; fi
done
printf 'working_directory=%s\n' "$PWD"
printf 'source_commit=%s\n' "$(git rev-parse HEAD)"
git status --short --untracked-files=no
test "$(git rev-parse HEAD)" = "$expected"
git diff --quiet
git diff --cached --quiet
test "$(cat "$build_dir/source-commit.txt")" = "$expected"
sha256sum --check "$build_dir/binary.sha256"
echo '=== model provenance ==='
cat models/model-revision.txt
cat models/SHA256SUMS
(cd models && sha256sum --check SHA256SUMS)
for f in models/Llama-2-7B-{F16,Q8_0,Q4_0}.gguf; do stat -c '%n %s bytes' "$f"; done
cp -- "$0" "$run_dir/runner.sh"
cp "$build_dir/CMakeCache.txt" "$run_dir/"
cp "$build_dir/compile_commands.json" "$run_dir/"
cp results/build-4167-x100.log "$run_dir/build.log"
cp models/SHA256SUMS models/model-revision.txt "$run_dir/"
echo '=== compiler and linked libraries ==='
gcc --version
g++ --version
cmake --version
ldd "$build_dir/bin/llama-bench"
echo '=== selected environment variables ==='
for name in OMP_NUM_THREADS OMP_PROC_BIND OMP_PLACES OPENBLAS_NUM_THREADS \
            GGML_SCHED_MAX_COPIES GGML_LOG_LEVEL; do
  printf '%s=%s\n' "$name" "${!name-<unset>}"
done
echo '=== benchmark help: defaults ==='
"$build_dir/bin/llama-bench" --help
cmd=(taskset -c "$cpus" "$build_dir/bin/llama-bench"
  -m models/Llama-2-7B-F16.gguf
  -m models/Llama-2-7B-Q8_0.gguf
  -m models/Llama-2-7B-Q4_0.gguf
  -p 512 -n 128 -b 2048 -ub 512
  -ctk f16 -ctv f16 -fa auto
  -ngl 0 -t "$threads" -r 5 --delay 30 -o md)
echo '=== exact command ==='
printf '%q ' "${cmd[@]}"; printf '\n'
echo '=== benchmark output: stdout + stderr ==='
"${cmd[@]}"
SCRIPT

bash -n run-4167.sh
bash run-4167.sh
```

Both standard output and standard error are terminals `results/4167-日時-t8-固有文字/run.log`. . . . . . . .
Even when the error occurs, the end code is recorded at the end of the log and the script ends with the same code.
The complete command in the log contains the model path, CPU fixed, and all explicit settings. The default setting is in the same log.`--help` and can be made in fixed source version.
Copy of CMakeCache, compile command, build log, and execution scripts is also saved in the measurement directory.
The environment variable is only defined as the comparison. The entire environment including the authentication Token is not dumped.
Temperature and frequency are pre-run and pre-run, and does not guarantee peak or slot ring in running.

The core measurement is the following command. For the same 3 models, the result of one core is saved in a separate log.

```bash
BENCH_CPUS=0 BENCH_THREADS=1 bash run-4167.sh
```

<a id="6-結果の読み方と比較時に残す情報"></a>

## 6. Information left when determining how to read the results

About each model `pp512`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`tg128`'tokens/s',`±` is the standard devreviation of iteration.
`pp512` input processing,`tg128` is a semantic generation, and two are independent tests.
`build:`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`c1d0e7a` Check CPU backend, threads, and actual Flash Attention settings.
`exit_status=0` is a success, but it does not indicate the correctness of the generated content.

| Items to be placed in the comparison table | RECORD |
|---|---|
| Machine, Memory, OS, CPU, Frequency, Temperature | Installed the run.log environment information, manually cooling and power supply conditions if needed |
| Source commit, backend, threads, FA, bach, KV type | run.log version, command, result |
| Model revision and SHA-256 | run.log and SHA256SUMS |
| Average and standard devrection between pp512 and tg128 | Results line for each model |
| Compiler and Build Settings | run.log、build.log、CMakeCache.txt、compile_commands.json |
| RECRUIT | Post link, model, commit, GPU or not |

First, do not mix F16 and Q4_0 compared with the same quantiization.
Note that even if the Apple side is the same commit, the difference is not matched with the previous model file.
To compare CPU alone, the other party machine needs to measure 1 thread and 1 core fixed with GPU.
Even if the model value matches, the current Qwen 3B result and the Llama 2 7B result will not be treated as a direct speed magnification.

To share the measurement folder, you can use the following:

```bash
# 実際のフォルダー名に置き換える
run_dir=results/4167-YYYYMMDDTHHMMSSZ-t8-XXXXXX
tar -czf "${run_dir}.tar.gz" "$run_dir"
```

Logs include hostnames and local paths. Please check the content before publishing.

<a id="7-確認範囲と出典"></a>

## 7. Scope and Source

We confirmed the CMake, execution argument, default value of the specified commit, and the model revision, size, and SHA-256 of the HUITING Face API.
The syntax of the bash is confirmed. The build of this commit on the Jupiter2 body, the model acquisition of about 24.43 GB, and the reasoning execution is not carried out at the time of the writing.
The actual survey results and actual machine-verified claims should be based on the log to be saved after the execution.

- [Discussion #4167](https://github.com/ggml-org/llama.cpp/discussions/4167)
- [COMMIT](https://github.com/ggml-org/llama.cpp/commit/c1d0e7a004015f23bc0233470b747b596f29b264)
- [llama-bench arguments and default implementation](https://github.com/ggml-org/llama.cpp/blob/c1d0e7a004015f23bc0233470b747b596f29b264/tools/llama-bench/llama-bench.cpp)
- [Configuring the SmartSC-V build](https://github.com/ggml-org/llama.cpp/blob/c1d0e7a004015f23bc0233470b747b596f29b264/ggml/src/ggml-cpu/CMakeLists.txt)
- [Fixed model revision](https://huggingface.co/ggml-org/Llama-2-7B-GGUF/tree/89336df15f5c87d43a345a4830e4b6a97a0001b4)
- [Model Metadata API](https://huggingface.co/api/models/ggml-org/Llama-2-7B-GGUF/revision/89336df15f5c87d43a345a4830e4b6a97a0001b4?blobs=true)
