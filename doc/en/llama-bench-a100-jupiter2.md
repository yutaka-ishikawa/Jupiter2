**English** | [日本語](../ja/llama-bench-a100-jupiter2.md)

<a id="jupiter2a100--ime2向けllamacppのビルドとベンチマーク"></a>

# Jupiter2: Build and write llama.cpp for A100/IME2

Created: 2026-11-10 (JST). Targets the 32 GiB model of Jupiter2, the Bianbu-based riscv64 Linux and bash.

Existing[Qwen Procedures](llama-bench-jupiter2.md), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,[Llama 2 7B / CV #4167](llama-bench-4167-jupiter2.md)This is an additional procedure that includes two types of models and measurement conditions to A100.
This document shows the compilation and execution procedure. The build and execution confirmation of this procedure on Jupiter2 actual machine is not carried out.

<a id="1-比較の設計"></a>

## 1. Comparison Design

A100 is VLEN=1024, X100 is VLEN=256. We used the special matrix instruction IME2 in A100, so we confirmed the public real-time and source.`opensolvers/llama.cpp` Use fork.
Simply the upstream version `taskset -c 8-15`...

| RECRUIT | Source Build | CPU |
|---|---|---|
| A100 of the Book | Fixed fork, SpacemiT ON, IME2 detection required | 8–15 to 1/2/4/8 core |
| X100 contrast of the book | Same fixed fork, SpacemiT OFF, sv on | 0–7 to 1/2 / 4 / 8 cores |
| Existing Qwen Results | Upstream of existing documents `3b4d6ab` | X100 |
| Existing 4167 results | Upstream of existing documents `c1d0e7a` | X100, Apple Post, Metal GPU |

Fixing fork in this document:`107ead2f23b83f1ab9da06d317558ec159e0f9be`（branch `x60-ime-rvv`）。
This is a version with the same K3 Banana Pi SM10, which has the IME2 public results. The result in SM10 is not replaced by the validation of Jupiter2.
**Please compare the A100 and X100 of this book, and then refer to the existing results.**
The model pp512/tg128 is the same as the above #4167.
The difference in speed includes CPU, IME, compiler, kernel, memory band, etc.

<a id="2-カーネルとツールチェーンの前提"></a>

## 2. Kernel and Toolchain Premises

CPU 0–7 assumes the X100 and 8–15 are A100. Please check the actual machine first.

```bash
uname -a
lscpu -e=CPU,ONLINE,MAXMHZ
grep -E 'processor|model name|isa' /proc/cpuinfo
ls -l /proc/set_ai_thread
gcc --version
g++ --version
as --version
```

`/proc/set_ai_thread` If not, you cannot start A100 in this procedure. Please prepare the corresponding Bianbu / Vendor kernel to provide A100 user space execution.
It is not a simple CPU affinity specification. If A100 is not compatible, check the kernel firmware response you are using.

The toolchain for public SM10 is Bianbu GCC 15.2.0 and binutils 2.46.
**GCC version number only does not guarantee IME2 response.** `vmadot`、`vpack.vv`、`vnspack.vv` Compiler and assembler are required to accept the etc.
This document handles native builds on Jupiter2 and uses the corresponding Bianbu package.
The scope of OS is used `apt-cache policy gcc g++ binutils` Please check it.
If you use another native tool chain `CC`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`CXX` to specify the absolute path.

Fork build documents also have SpacemiT cross tool chains, but the archives are**x86_64 host**. .
The executable file on Jupiter2 cannot be started. If you do not mix it with the command of this document, you can add the target ABI to sysroot/glibc separately.

<a id="3-依存パッケージと固定ソースの取得"></a>

## 3. Get dependencies and fixed sources

```bash
sudo apt update
sudo apt install -y git cmake build-essential binutils curl python3 util-linux \
  libcurl4-openssl-dev libssl-dev
mkdir -p "$HOME/llama-a100"
cd "$HOME/llama-a100"
git clone --depth 1 --branch x60-ime-rvv https://github.com/opensolvers/llama.cpp.git src
cd src
git fetch --depth 1 origin 107ead2f23b83f1ab9da06d317558ec159e0f9be
git checkout --detach 107ead2f23b83f1ab9da06d317558ec159e0f9be
mkdir -p models results
```

Here is `src` Run within. Two existing working trees will not change.
The model 4 file is about 24.72 GiB. It is recommended to have a disk space of 40 GiB or more because there are two types of build and a temporary file.
32 Perform one by one without simultaneous loading of all models with GiB RAM. Stop other large processing before running.

<a id="4-a100とx100を別ビルドする"></a>

## 4. Build A100 and X100 separately

Create and execute the following script. Build is done on the X100 side of the normal, and execute the A100 of the generated file in the latter step.
A100 configuration log `RISCV64_SPACEMIT_IME2` Stop if it doesn’t happen. Do not override the CMake variable manually with success.

```bash
cat > build-a100.sh <<'BUILD'
#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$(realpath -- "$0")")"
expected=107ead2f23b83f1ab9da06d317558ec159e0f9be
test "$(git rev-parse HEAD)" = "$expected"
git diff --quiet
git diff --cached --quiet
mkdir -p results
for target in a100 x100; do
  build_dir="build-$target"
  on=OFF
  if [[ $target == a100 ]]; then on=ON; fi
  (
    set -x
    date -u --iso-8601=seconds
    git rev-parse HEAD
    "${CC:-gcc}" --version
    "${CXX:-g++}" --version
    as --version
    cmake --version
    taskset -c 0-7 cmake -S . -B "$build_dir" \
      -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
      -DCMAKE_C_COMPILER="${CC:-gcc}" -DCMAKE_CXX_COMPILER="${CXX:-g++}" \
      -DGGML_NATIVE=OFF -DGGML_CPU_ALL_VARIANTS=OFF \
      -DGGML_CPU_RISCV64_SPACEMIT="$on" -DGGML_CPU_REPACK=OFF \
      -DGGML_RVV=ON -DGGML_RV_ZFH=ON -DGGML_RV_ZVFH=ON \
      -DGGML_RV_ZBA=ON -DGGML_RV_ZICBOP=ON -DGGML_RV_ZIHINTPAUSE=ON \
      -DGGML_RV_ZVFBFWMA=OFF -DGGML_XTHEADVECTOR=OFF \
      -DGGML_OPENMP=OFF -DGGML_BLAS=OFF -DGGML_CUDA=OFF -DGGML_VULKAN=OFF \
      -DLLAMA_BUILD_TESTS=OFF -DLLAMA_BUILD_EXAMPLES=OFF \
      -DLLAMA_BUILD_SERVER=ON -DLLAMA_BUILD_TOOLS=ON \
      -DLLAMA_BUILD_UI=OFF -DLLAMA_USE_PREBUILT_UI=OFF
  ) 2>&1 | tee "results/configure-$target.log"
  if [[ $target == a100 ]]; then
    grep -E '^RISCV64_SPACEMIT_IME_SPEC:.*RISCV64_SPACEMIT_IME2' \
      "results/configure-$target.log"
  fi
  (
    set -x
    taskset -c 0-7 cmake --build "$build_dir" \
      --target llama-bench llama-cli -j4
  ) 2>&1 | tee "results/build-$target.log"
  git rev-parse HEAD > "$build_dir/source-commit.txt"
  sha256sum "$build_dir/bin/llama-bench" "$build_dir/bin/llama-cli" \
    > "$build_dir/binary.sha256"
done
BUILD
bash -n build-a100.sh
bash build-a100.sh
```

This fixed fork `tools/CMakeLists.txt`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`LLAMA_BUILD_SERVER=ON` Only if `tools/cli` Add to
For that reason `llama-cli` To build `LLAMA_BUILD_SERVER=ON` necessary.
UI build and get `LLAMA_BUILD_UI=OFF`、`LLAMA_USE_PREBUILT_UI=OFF` void.
`--target llama-bench llama-cli` Build the target and dependencies you need. You don’t need to start the server.

In the previous version of the game procedure `No rule to make target 'llama-cli'` If `llama-bench` may have already been successful.
`build-a100.sh` Fixed the SERVER specification in the above,`bash build-a100.sh` Re-run.
You can reuse existing objects with CMake reconfiguring in the same build directory, and the recent records will be updated when complete.

`GGML_CPU_REPACK=OFF` This fork is based on the SpacemiT build procedure. The contrast X100 is the same.
Therefore, all the conditions and the upstream X100 build of the past are not the same.
IME2 detection failure `build-a100/CMakeFiles/` configure error log and `results/configure-a100.log` Check
Use a new build directory or create a compiler `build-a100` / `build-x100` Remove only and reset.
If the build is stopped by OMM `-j2` reduces to. Keep the build tree that contains the shared library, without moving only the binary.

<a id="5-モデルの再利用または取得"></a>

## 5. Reuse or acquisition of models

If you have a model of an existing procedure, you can use the same file as below:`models/` Copy or symbolic link to verify the process.
If the zip code matches, no re-download is required. The reading at the time of verification is not included in the measurement time.

```bash
cat > models/SHA256SUMS <<'SUMS'
626b4a6678b86442240e33df819e00132d3ba7dddfe1cdc4fbb18e0a9615c62d  qwen2.5-3b-instruct-q4_k_m.gguf
8f20162e86d65aa0f3b799e326149d6fe247eef2e2d0af5626e1942b8acb8851  Llama-2-7B-F16.gguf
62cfe8faf481dae6e84f01763fc84f1a5a4ffaaf4800a54f2ab81ea7128deae1  Llama-2-7B-Q8_0.gguf
1f85eb184e6a4e531e1419fe1a9c43dd4914ebadf4452c6b1f2cc829679fe8f4  Llama-2-7B-Q4_0.gguf
SUMS
cat > models/SOURCES.tsv <<'SOURCES'
Qwen/Qwen2.5-3B-Instruct-GGUF 7dabda4d13d513e3e842b20f0d435c732f172cbe qwen2.5-3b-instruct-q4_k_m.gguf
ggml-org/Llama-2-7B-GGUF 89336df15f5c87d43a345a4830e4b6a97a0001b4 Llama-2-7B-F16.gguf
ggml-org/Llama-2-7B-GGUF 89336df15f5c87d43a345a4830e4b6a97a0001b4 Llama-2-7B-Q8_0.gguf
ggml-org/Llama-2-7B-GGUF 89336df15f5c87d43a345a4830e4b6a97a0001b4 Llama-2-7B-Q4_0.gguf
SOURCES
(
set -euo pipefail
while read -r repo revision file; do
  if [[ ! -f models/$file ]]; then
    curl --fail --location --retry 3 --continue-at - \
      --output "models/$file.part" \
      "https://huggingface.co/$repo/resolve/$revision/$file"
    mv -- "models/$file.part" "models/$file"
  fi
done < models/SOURCES.tsv
(cd models && sha256sum --check SHA256SUMS)
)
```

If the value of the existing file is unmatched, it will stop and re-acquire only the file.
If you want to get Qwen only, you can get only one line of Qwen from SOURCES.tsv.
The following executable scripts can be used to verify the selected model only, so you can also use Qwen before Llama 2 7B is acquired.
No text data sets for speed measurement are required. Please check the model card for each model.

<a id="6-a100への登録とcpu固定を行うランチャー"></a>

## 6. Launcher to register and fix CPU to A100

`/proc/set_ai_thread` RECRUIT**PID of the process to actually exec**Write.
After registering with the shell, take over the same PID `exec taskset ...` Start.
`sudo echo ... > /proc/...` sudo is not applied to redirects, so use the following launcher:

```bash
cat > launch-a100.sh <<'LAUNCH'
#!/usr/bin/env bash
set -euo pipefail
cpus=$1
shift
[[ -e /proc/set_ai_thread ]] || { echo 'Missing /proc/set_ai_thread' >&2; exit 2; }
# 先にPIDを確定する。パイプ内でBASHPIDを評価しない。
pid=$BASHPID
if [[ -w /proc/set_ai_thread ]]; then
  printf '%s\n' "$pid" > /proc/set_ai_thread
else
  sudo -n sh -c 'printf "%s\n" "$1" > /proc/set_ai_thread' sh "$pid"
fi
printf 'ai_registration_pid=%s cpu_list=%s\n' "$pid" "$cpus" >&2
exec taskset -c "$cpus" "$@"
LAUNCH
bash -n launch-a100.sh
```

If you do not write in general user, before execution `sudo -v` sudo is used to authenticate the launcher. The llama body remains the original user.
You do not need to permanently open the permissions to all users.
In the next section, the internal IME worker may reset CPU affinity `SPACEMIT_PERFER_CORE_ID` set to the same core set.
The spelling is as implemented `PERFER`. .`SPACEMIT_CORE_ARCH` does not disguise the actual machine's detection result.

<a id="7-qwen--llama-2-7bの実行と比較用ログ"></a>

## 7. Qwen / Llama 2 7B executable log

Save the following script. You can select the model, measurement condition and CPU, and save the log and build information in each dedicated folder.
A100 `-v` output IME state and after completion `use_ime2: 1` If the measurement is not found, the measurement is not established.

```bash
cat > run-a100-bench.sh <<'RUN'
#!/usr/bin/env bash
set -Eeuo pipefail
cd -- "$(dirname -- "$(realpath -- "$0")")"
target=${1:-a100}
suite=${2:-qwen}
threads=${3:-8}
case $target in a100) base=8;; x100) base=0;; *) exit 2;; esac
case $threads in 1|2|4|8) ;; *) echo 'threads: 1,2,4,8 only'; exit 2;; esac
case $suite in
  qwen) models=(qwen2.5-3b-instruct-q4_k_m.gguf); batch=512; fa=off; delay=0;;
  llama2) models=(Llama-2-7B-F16.gguf Llama-2-7B-Q8_0.gguf Llama-2-7B-Q4_0.gguf)
          batch=2048; fa=auto; delay=30;;
  *) echo 'suite: qwen or llama2'; exit 2;;
esac
cpus=$(seq -s, "$base" "$((base+threads-1))")
expected=107ead2f23b83f1ab9da06d317558ec159e0f9be
build_dir="build-$target"
mkdir -p results
run_dir=$(mktemp -d "results/${target}-${suite}-t${threads}-$(date -u +%Y%m%dT%H%M%SZ)-XXXXXX")
# 事前チェックで停止しても保存場所と状態を残す。
: > "$run_dir/bench.log"
printf 'preflight\n' > "$run_dir/status.txt"
exec > >(tee "$run_dir/run.log") 2>&1
phase=preflight
trap 'error_status=$?; printf "ERROR phase=%s line=%s status=%s command=%q\n" "$phase" "$LINENO" "$error_status" "$BASH_COMMAND" >&2' ERR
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
  trap - EXIT ERR
  set +e
  echo '=== after ==='; snapshot
  printf 'phase=%s exit_status=%s\n' "$phase" "$status" > "$run_dir/status.txt"
  if [[ $phase == preflight ]]; then
    echo 'Benchmark was NOT started. bench.log is empty; inspect ERROR in run.log.'
  fi
  printf 'phase=%s exit_status=%s run_directory=%s\n' "$phase" "$status" "$run_dir"
  exit "$status"
}
trap finish EXIT
printf 'target=%s suite=%s threads=%s cpu_list=%s\n' "$target" "$suite" "$threads" "$cpus"
echo '=== before ==='; snapshot
uname -a
cat /etc/os-release
lscpu
cat /proc/cpuinfo
printf 'source_commit=%s\n' "$(git rev-parse HEAD)"
git status --short --untracked-files=no
test "$(git rev-parse HEAD)" = "$expected"
git diff --quiet
git diff --cached --quiet
test "$(cat "$build_dir/source-commit.txt")" = "$expected"
cat "$build_dir/binary.sha256"
sha256sum --check "$build_dir/binary.sha256"
cat models/SOURCES.tsv
args=()
for model in "${models[@]}"; do
  awk -v name="$model" '$2==name {print}' models/SHA256SUMS > "$run_dir/check.sha256"
  test -s "$run_dir/check.sha256"
  (cd models && sha256sum --check "../$run_dir/check.sha256")
  stat -Lc '%n %s bytes' "models/$model"
  args+=(-m "models/$model")
done
cp models/SOURCES.tsv models/SHA256SUMS "$run_dir/"
cp "$build_dir/CMakeCache.txt" "$build_dir/compile_commands.json" "$run_dir/"
cp "results/configure-$target.log" "$run_dir/configure.log"
cp "results/build-$target.log" "$run_dir/build.log"
cp -- "$0" launch-a100.sh "$run_dir/"
echo '=== binary and configuration ==='
ldd "$build_dir/bin/llama-bench"
cat "$build_dir/CMakeCache.txt"
# 親シェルからのSpacemiT設定を除去し、この測定の設定だけを渡す。
envargs=(env -u SPACEMIT_CORE_ARCH -u SPACEMIT_PERFER_CORE_ARCH
  -u SPACEMIT_PERFER_CORE_ID -u SPACEMIT_MEM_BACKEND
  -u SPACEMIT_DISABLE_TCM -u SPACEMIT_HYBRID)
if [[ $target == a100 ]]; then
  envargs+=(SPACEMIT_DISABLE_TCM=1 SPACEMIT_PERFER_CORE_ARCH=a064
    "SPACEMIT_PERFER_CORE_ID=$cpus")
  launcher=(bash launch-a100.sh "$cpus")
  printf 'SPACEMIT_DISABLE_TCM=1 SPACEMIT_PERFER_CORE_ARCH=a064 SPACEMIT_PERFER_CORE_ID=%s\n' "$cpus"
else
  launcher=(taskset -c "$cpus")
fi
for name in OMP_NUM_THREADS OMP_PROC_BIND OPENBLAS_NUM_THREADS GGML_LOG_LEVEL; do
  printf '%s=%s\n' "$name" "${!name-<unset>}"
done
cmd=("${envargs[@]}" "${launcher[@]}" "$build_dir/bin/llama-bench"
  "${args[@]}" -ngl 0 -t "$threads" -p 512 -n 128 -b "$batch" -ub 512
  -ctk f16 -ctv f16 -fa "$fa" -r 5 --delay "$delay" -v -o md)
echo '=== exact command ==='
printf '%q ' "${cmd[@]}"; printf '\n'
echo '=== stdout + stderr ==='
phase=benchmark
printf 'benchmark\n' > "$run_dir/status.txt"
set +e
"${cmd[@]}" 2>&1 | tee "$run_dir/bench.log"
pipeline_status=("${PIPESTATUS[@]}")
status=${pipeline_status[0]}
if [[ $status == 0 ]]; then status=${pipeline_status[1]}; fi
set -e
test "$status" -eq 0 || exit "$status"
if [[ $target == a100 ]]; then
  grep -Eq 'use_ime2: *1' "$run_dir/bench.log" || {
    echo 'UNVERIFIED: no use_ime2: 1; do not report as IME2 result'; exit 3;
  }
fi
phase=completed
echo 'Benchmark completed; review core mask, output rows, and correctness separately.'
RUN
bash -n run-a100-bench.sh

# /procへの登録にsudoが必要な場合、実行前に認証する
sudo -v
bash run-a100-bench.sh a100 qwen 8
bash run-a100-bench.sh x100 qwen 8
```

`run.log` includes environment, date, complete command, source, model revision / SHA-256, binary, CMake, result and end code.
`bench.log` llama-bench standard output and standard error are saved after the first time.`status.txt` にstage(preflight / src / completed) and exit code,`run.log` disable failed line numbers and commands. To leave the diagnosis `2>/dev/null`. . .
build/configure log, in the same measurement foldercompile_commands.jsonSave the executable script.
IME Settings `mem_backend` Use the default value of this version to check the actual value in the start log. TCM is disabled.
`use_ime2: 1` does not guarantee that all operations and full-quantity were processed in IME2.

For A100 startup log, please check the following if 8 core measurement. If 1 core, mask `100` 2 cores `300` gang core `f00`. .

```text
use_ime2: 1
use_ime1: 0
perfer_core_arch_id: a064
cpu_mask: ff00
```

If there is any doubt in the placement of internal workers, on another terminal during execution `ps -eLo pid,tid,psr,comm` check and target TID `taskset -pc TID` Please do not use the following:
The temperature and frequency of the operation cannot be determined that the throttling was not performed during the execution.

<a id="benchlogがないまたは空の場合"></a>

### If you do not have a log or empty

The old script is the first time just before the game `bench.log` In order to make a file, the file does not exist if it is stopped by the pre-check of the version, the contents, and the necessary files.
You can not specify which check has stopped by the information that the file is missing.
Real Work Tree `src`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`run.log` Check the end.

```bash
tail -n 80 results/a100-qwen-t8-20261110T040719Z-e6is4V/run.log
```

New version with the block of the gang section `run-a100-bench.sh` Regenerate. executing scripts are not changed only by updating the document.
In the execution before the successful build is completed `source-commit.txt` s `binary.sha256` may not be generated.`build-a100.sh` to the end.
Please do not remove the hoodie or commit check.
In the case of failure during the measurement, the result line may remain only partially, so please check the end code and all expected results line.

<a id="8-1--2--4--8コア測定とllama-2-7b"></a>

## 8. Lama 2 7B with 1/2/4/8 core measurement

A100 uses CPU 8 and X100 for core measurement. The core selection inside is also limited to the same set.
Because the generation may be 4 cores faster than 8 cores, please evaluate the input processing and the generation separately.

```bash
(
set -euo pipefail
sudo -v
for threads in 1 2 4 8; do
  # sudoの認証が切れていたら、A100登録前に更新する
  sudo -v
  bash run-a100-bench.sh a100 qwen "$threads"
  bash run-a100-bench.sh x100 qwen "$threads"
done
)

# Llama 2 7Bの3種類。まず8コアで実行する
sudo -v
bash run-a100-bench.sh a100 llama2 8
bash run-a100-bench.sh x100 llama2 8

# Llama 2 7Bの1コア測定
sudo -v
bash run-a100-bench.sh a100 llama2 1
bash run-a100-bench.sh x100 llama2 1
```

Qwen requires two lines, and Llama 2 7B requires six lines of three models x two tests.
`pp512`, , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,`tg128` Check each average and standard devretion, threads, model name, FA, and build.
Qwen is the same as the existing procedure `b=512 / ub=512 / fa=off` Llama 2 7B is the same as for 4167 `b=2048 / ub=512 / fa=auto`. .
However, since it is fork version, it does not describe the result that matches the fixed commit of Discussion.
**Do not handle any results that cannot be confirmed correctly as the result of a speed comparison.**

<a id="9-実際の文章生成による確認"></a>

## 9. Real-time text generation

llama-bench is a synthetic measure of the speed of the synthetic Token, which does not verify the correctness or iteration of the response.
In the public fork, it is also reported that iteration abnormality was reported by separate quantiization, so each model is confirmed by short sentence generation.
Here is an example of Qwen. If necessary, replace it with three Llama 2 files.
base Llama 2 is not a model for response, so check the validity of the sentence coherence.

```bash
(
set -euo pipefail
sudo -v
quality_log="results/quality-a100-$(date -u +%Y%m%dT%H%M%SZ)-$$.log"
cmd=(env SPACEMIT_DISABLE_TCM=1 SPACEMIT_PERFER_CORE_ARCH=a064
  SPACEMIT_PERFER_CORE_ID=8,9,10,11,12,13,14,15
  bash launch-a100.sh 8,9,10,11,12,13,14,15 build-a100/bin/llama-cli
  -m models/qwen2.5-3b-instruct-q4_k_m.gguf
  -ngl 0 -t 8 -tb 8 -c 1024 -n 64 --temp 0 --single-turn
  -p 'Explain RISC-V vector extensions in two short sentences.')
{
  date -u --iso-8601=seconds
  git rev-parse HEAD
  sha256sum models/qwen2.5-3b-instruct-q4_k_m.gguf
  printf '%q ' "${cmd[@]}"; printf '\n'
  "${cmd[@]}"
} 2>&1 | tee "$quality_log"
)
```

Checks the abnormal characters, the same Token, the NaN, and the crash. Even if a normal short sentence is present, it will not be a comprehensive value verification.
Speed log and quality log are left separately, and the result table is filled in.

<a id="10-トラブルシュートと確認範囲"></a>

## 10. Problem shooting and confirmation range

| SYMPTOM | Contact Us |
|---|---|
| `No rule to make target llama-cli` | `LLAMA_BUILD_SERVER=ON` reconfigure CMake. Rerun the above build script |
| IME2 is not found in CMake | Corresponsible Bianbu gcc / g++ / assembler? Check the configuration error and actual -march |
| `/proc/set_ai_thread` No | The corresponding bender kernel is required. |
| sudo authentication error | A100 Before Start `sudo -v`. Check the log and rerun |
| Illegal instruction | IME2 detection, A100 registration, CPU mask, corresponding kernel and instruction, CPU placement check |
| `use_ime2: 1` No | `-v` and check backend log. Treat as unaffected |
| cpu_mask differs from the specified | `SPACEMIT_PERFER_CORE_ID` CPU placement, check the affinity of each TID |
| OOM / Killed | Check the other processing, swap, memory use, and IME conversion area while running. Record as a separate condition when changing the number of threads or ub. |
| 8 cores are slow | 1 / 2 / 4 Check core results. Separate input processing and generation |
| Output is iterated and damaged | Fixed speed comparison and confirmed model sampling and quantiization |

When creating this document, we confirmed the fixed fork source, IME2 detection condition, startup processing, model metadata, and bash syntax.
Compile, model acquisition, IME2 execution, debug, and speed measurement on Jupiter2 is not implemented. Please update the verification range with actual device log.
Two existing documents are not modified.

<a id="11-出典"></a>

## 11. RECRUIT

- [Fixed fork](https://github.com/opensolvers/llama.cpp/tree/107ead2f23b83f1ab9da06d317558ec159e0f9be)
- [SpacemiT Build Procedure](https://github.com/opensolvers/llama.cpp/blob/107ead2f23b83f1ab9da06d317558ec159e0f9be/docs/build-riscv64-spacemit.md)
- [IME compiler detection](https://github.com/opensolvers/llama.cpp/blob/107ead2f23b83f1ab9da06d317558ec159e0f9be/ggml/src/ggml-cpu/cmake/FindSMTIME.cmake)
- [Core selection and IME setting](https://github.com/opensolvers/llama.cpp/blob/107ead2f23b83f1ab9da06d317558ec159e0f9be/ggml/src/ggml-cpu/spacemit/ime_env.cpp)
- [SM10/K3 Toolchain, Startup, and Core Number](https://github.com/opensolvers/benchmarks/blob/main/llamacpp/results_sm10_q4_0.md)
- [Test by model and check quality in the same fork commit](https://github.com/opensolvers/benchmarks/blob/main/llamacpp/results_sm10_model_suite.md)
- [Discussion #4167](https://github.com/ggml-org/llama.cpp/discussions/4167)
- [Qwen fixed revision](https://huggingface.co/Qwen/Qwen2.5-3B-Instruct-GGUF/tree/7dabda4d13d513e3e842b20f0d435c732f172cbe)
- [Llama 2 fixed revision](https://huggingface.co/ggml-org/Llama-2-7B-GGUF/tree/89336df15f5c87d43a345a4830e4b6a97a0001b4)

- [Condition of validating CLI target](https://github.com/opensolvers/llama.cpp/blob/107ead2f23b83f1ab9da06d317558ec159e0f9be/tools/CMakeLists.txt)
