# WEEK1 —— 2026.12.01（周二）～ 12.06（周日）

> 每天 21:00–22:15，周六晚 18:30–21:30 是唯一连续时段，周日 6 小时主力产出。
> **每个任务 90 分钟上限**，超时就记下卡点、跳下一个。
> 12/20 之前没有 Linux，所以本周全部在 Windows 上做——能做的比原计划多。
>
> 今天（12/01）的真实进度已经推到「缺陷 1 已定位并修好」，所以这周不是从零开始。

---

## 本周唯一目标

把「能跑通的项目」变成「**能编译、能跑、有数字、别人 60 秒能看懂**的项目」。

## 逐日

### 12/01 周二 21:00（40 分钟，今晚就做完）

- [ ] 把 `week1/` 里的文件铺到 `D:\C++\Cplusplus\Project\ConcurrentMemoryPool\`
      （`CMakeLists.txt`、`bench/`、`patch/`、`README.md`、`DESIGN.md`、`BENCHMARK.md`、`PORTING_LINUX.md`、`.gitignore`）
- [ ] 按 [patch/APPLY.md](patch/APPLY.md) 第 0～2 步打补丁（转 UTF-8 + 放 `PageMap64.h` + 改 `PageCache.h` 两行）
- [ ] 跑 `build\probe.exe`，确认 `covered = NO` 但**不崩**、退出码 0
- [ ] `git add . && git commit -m "build: cmake + benchmark + pagemap fix"`，推到 Gitee 和 GitHub

> 今晚不做的事：不改 `Common.h` 的 Linux 分支（那是 12/20 的活），不优化性能。

### 12/02 周三 21:00（60 分钟）

- [ ] 打开 VS，把 `/utf-8` 加进 `ConcurrentMemoryPool.vcxproj`（`AdditionalOptions`），确认原来能跑的 `Benchmark.cpp` 还能编过
- [ ] 跑一次 `bench.exe 50000 3`，把数字贴进 README 的数据表
- [ ] commit

### 12/03 周四 21:00（60 分钟）

- [ ] 配置 GitHub 双远程（10 分钟）：

```bash
git remote set-url --add --push origin git@gitee.com:vvvyw/Cplusplus.git
git remote set-url --add --push origin git@github.com:vvvyw/Cplusplus.git
git push origin master
```

- [ ] 建 `github.com/pifu954/pifu954` 仓库，把 `PROFILE_README.md` 填好贴上
- [ ] 确认 GitHub 首页能看到今天之前的提交（时间证据的第一段）

### 12/04 周五 21:00（60 分钟）

- [ ] 写 `patch/probe_pageid.cpp` 的**扩展版**：加一条断言"页号超过 4GB 容量时必须仍能正确 free"
- [ ] 跑 ASan（`-DMP_SANITIZE=address`），把发现的问题记进 `DESIGN.md` 缺陷清单
- [ ] commit

### 12/05 周六 18:30–21:30（3 小时，本周最重要的一段）

- [ ] 补 `test_bigmerge.cpp`：验证 `DESIGN.md` 缺陷 2（大块 span 未置 `_isUse` 会不会被合并吞掉）
  - 写不出来就在 `DESIGN.md` 里写"我尝试了 X 种构造，没能复现，因为 Y"——**这同样算完成**
- [ ] 更新 `DESIGN.md`：把第 4 节的"待确认"改成"已确认"或"已排除"
- [ ] commit

### 12/06 周日 9:00–12:00（3 小时）

- [ ] README 通读一遍：一个没看过这个项目的人，能不能在 60 秒内知道"这是什么、快多少、怎么跑"
- [ ] 架构图（mermaid）在 GitHub 上渲染是否正常
- [ ] commit + 写一条 progress（做了什么 / 卡在哪 / 下周做什么）

### 周日下午留空，不安排。

---

## 验收标准（周日晚上逐条勾）

- [ ] `cmake -B build && cmake --build build` 零 error
- [ ] `bench.exe` 输出完整表格，进程退出码 0
- [ ] README 里有一张**真实数字**的表（不是模板）
- [ ] `probe.exe` 能复现/验证缺陷 1
- [ ] 12/01 到 12/06 **每天至少 1 次 commit**
- [ ] GitHub 上能看到这些提交

最后一条看着最水，但它是你 15 个月「时间证据」的第一段。断一天，后面就容易断一周。

## 卡住了怎么办

- **`cmake` 找不到编译器** → 用 VS 的 "x64 Native Tools Command Prompt" 打开终端，或 `cmake -G "Visual Studio 17 2022"`
- **`git push` 报权限** → GitHub 要 SSH key 或 token；10 分钟搞不定就先只推 Gitee，明天再说
- **`probe.exe` 还是崩** → 说明 `PageCache.h` 没改对，`grep TCMalloc_PageMap1` 确认一下旧类型已经不在了
- **某个任务超 90 分钟** → 写进 README 的 Known issues，跳下一个。**不要为一件事熬到凌晨两点**，那会毁掉整周。
