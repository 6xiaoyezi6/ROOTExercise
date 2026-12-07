# 多 hit 处理：代码与结果

## 1. NaI / Plastic

约定 `plasticDetectorNumber = 1`、`naiDetectorNumber = 2`。以下为已有 ROOT 分支绑定后的代码片段，需要 `<cmath>`、`<vector>`、`<numeric>`、`<algorithm>`。

统一使用这个 Event 举例，能量单位为 MeV，路程单位为 mm：

| Index | Detector | Particle | TrackID | Energy | Path |
|---|---|---|---|---|---|
| 0 | Plastic | proton | 1 | 4.5 | 5.2 |
| 1 | NaI | proton | 1 | 75.0 | 40.0 |
| 2 | Plastic | proton | 2 | 2.0 | 3.0 |
| 3 | NaI | proton | 2 | 5.0 | 2.0 |
| 4 | NaI | electron | 3 | 0.5 | 1.0 |

下面各情况的代码均放在 Event 循环内部，变量每个 Event 重新初始化：

```cpp
for (Long64_t entry = 0; entry < tree->GetEntries(); ++entry) {
    tree->GetEntry(entry);
    // 放入下面某一种情况的代码
}
```

### 情况 A：按 TrackID 配对，逐条重建

```cpp
for (size_t i = 0; i < multiScattering->GetMultiplicity(); ++i) {
    if (multiScattering->GetDetectorNumber(i) != naiDetectorNumber) continue;
    if (multiScattering->GetParticleName(i) != "proton") continue;

    Double_t naiEnergyMeV = multiScattering->GetEnergyDeposite(i);
    if (!std::isfinite(naiEnergyMeV) || naiEnergyMeV <= 0.0) continue;
    Double_t plasticPathMm = -1.0;

    for (size_t j = 0; j < multiScattering->GetMultiplicity(); ++j) {
        if (multiScattering->GetDetectorNumber(j) != plasticDetectorNumber) continue;
        if (multiScattering->GetParticleName(j) != "proton") continue;
        if (multiScattering->GetTrackID(j) != multiScattering->GetTrackID(i)) continue;

        Double_t path = multiScattering->GetPathLengthInMaterial(j);
        if (!std::isfinite(path) || path <= 0.0) continue;

        plasticPathMm = path;
        break;
    }

    if (plasticPathMm <= 0.0) continue;
    // 在这里放入后面的“公共重建代码”
}
```

**结果：**得到两组 `(naiEnergyMeV, plasticPathMm)`：`(75.0, 5.2)`、`(5.0, 3.0)`。若重建结果有效，填谱两次。

同一 TrackID 有多条 Plastic 记录时只取第一条有效路程；有多条 NaI 记录时逐条处理，不自动合并。

### 情况 B～E：先用 vector 保存，再选择处理方式

在 Event 内先执行下面的收集代码，然后从 B～E 中选一段接在后面：

```cpp
std::vector<Double_t> naiEnergies;
std::vector<Double_t> plasticPaths;

for (size_t i = 0; i < multiScattering->GetMultiplicity(); ++i) {
    if (multiScattering->GetParticleName(i) != "proton") continue;

    if (multiScattering->GetDetectorNumber(i) == naiDetectorNumber) {
        Double_t energy = multiScattering->GetEnergyDeposite(i);
        if (std::isfinite(energy) && energy > 0.0)
            naiEnergies.push_back(energy);
    }
    else if (multiScattering->GetDetectorNumber(i) == plasticDetectorNumber) {
        Double_t path = multiScattering->GetPathLengthInMaterial(i);
        if (std::isfinite(path) && path > 0.0)
            plasticPaths.push_back(path);
    }
}

if (naiEnergies.empty() || plasticPaths.empty()) continue;
```

**保存结果：**`naiEnergies = {75.0, 5.0}`，`plasticPaths = {5.2, 3.0}`。
两个 vector 的相同下标不代表同一条轨迹。

#### B：取第一条有效质子 hit

```cpp
Double_t naiEnergyMeV = naiEnergies.front();
Double_t plasticPathMm = plasticPaths.front();
// 接公共重建代码
```

**结果：**`(75.0, 5.2)`，最多填谱一次。结果依赖 hit 的存储顺序。

#### C：累加所有 NaI 质子 hit

```cpp
Double_t naiEnergyMeV = std::accumulate(
    naiEnergies.begin(), naiEnergies.end(), 0.0);
Double_t plasticPathMm = plasticPaths.front();
// 接公共重建代码
```

**结果：**`(80.0, 5.2)`，最多填谱一次。电子的 `0.5 MeV` 不参与求和。
本例合并了两个不同质子的能量，不能直接解释为单个质子的剩余动能。

#### D：取 NaI 沉积能量最大的质子 hit

```cpp
Double_t naiEnergyMeV = *std::max_element(
    naiEnergies.begin(), naiEnergies.end());
Double_t plasticPathMm = plasticPaths.front();
// 接公共重建代码
```

**结果：**`(75.0, 5.2)`，最多填谱一次。Plastic 仍取第一条有效路程，未与最大能量 hit 配对。

#### E：只保留 NaI 和 Plastic 各一条有效质子 hit 的 Event

```cpp
if (naiEnergies.size() != 1 || plasticPaths.size() != 1) continue;

Double_t naiEnergyMeV = naiEnergies.front();
Double_t plasticPathMm = plasticPaths.front();
// 接公共重建代码
```

**结果：**本例两个 vector 的大小均为 2，整个 Event 被跳过，不填谱。
筛选的是 hit 数量；单条 hit 不保证来自目标质子，也不保证跨探测器配对正确。

### 情况 F：累加所有粒子的 NaI 沉积能量

```cpp
Double_t naiEnergyMeV = 0.0;
Int_t naiMultiplicity = 0;

for (size_t i = 0; i < multiScattering->GetMultiplicity(); ++i) {
    if (multiScattering->GetDetectorNumber(i) != naiDetectorNumber) continue;

    Double_t energy = multiScattering->GetEnergyDeposite(i);
    if (!std::isfinite(energy) || energy <= 0.0) continue;

    naiEnergyMeV += energy;
    ++naiMultiplicity;
}
```

**结果：**`naiEnergyMeV = 80.5`，`naiMultiplicity = 3`，包含电子的 `0.5 MeV`。
此段只计算总沉积能量，未选择 Plastic 路程，也未填谱。只对同一读出通道、同一积分时间窗口内的记录求和；不同晶体应分别处理。沉积能量总和还不等于包含光输出非线性等效应的探测器响应。

### 公共重建代码

在 A 的配对位置，或 B～E 的选择代码之后，放入下面代码。所用能损表、质量、束流能量、角度及直方图对象需已初始化，`cosProtonAngle` 应对应当前重建的质子。

```cpp
Double_t protonEnergyMeV = plasticLoss->EvaluateInitialEnergyFromPath(
    naiEnergyMeV * NPUNITS::MeV,
    plasticPathMm * NPUNITS::mm) / NPUNITS::MeV;

if (!std::isfinite(protonEnergyMeV)) continue;

Double_t ex = NPL::TTwoBodyKinematics::MissingMass(
    be10->MassAMU, proton->MassAMU,
    proton->MassAMU, be10->MassAMU,
    beamEnergyMeV, protonEnergyMeV, cosProtonAngle);

if (!std::isfinite(ex)) continue;

hTpNaIPlas->Fill(protonEnergyMeV);
hExNaIPlas->Fill(ex);
```

**最终效果：**每组有效输入向动能谱和激发能谱各填一次。上述示例给出的是代码选择结果；具体动能、激发能数值需实际能损表和运动学输入才能计算。将 NaI 沉积能量作为剩余动能，还要求目标质子在 NaI 中充分停住且相关能量已计入。

以上 `TrackID`、`ParticleName` 和材料内路程均为模拟信息；去掉 TrackID 后，其余真值信息仍需在实验分析中由 PID 和径迹重建等替代。

## 2. NPTool：RecoilGAGG hit

下面四种代码均放在已有 Event 循环内部。假设 `GetRecoilGAGGHits()` 按顺序返回：

| Hit | ParticleName | Energy (MeV) | CrystalNbr | RecoilGAGGType |
|---|---|---|---|---|
| 0 | proton | 5.0 | 2 | Left |
| 1 | proton | 75.0 | 4 | Right |
| 2 | electron | 0.5 | 4 | Right |

### 情况 A：取第一条有效质子 hit

```cpp
Double_t Energy = -999.0;

for (const TRecoilGAGGHit& hit : recoilGAGG->GetRecoilGAGGHits()) {
    if (hit.ParticleName != "proton") continue;
    if (!std::isfinite(hit.Energy) || hit.Energy <= 0.0) continue;

    Energy = hit.Energy;
    break;
}
```

**结果：**`Energy = 5.0`。后面的 `75.0` 不再读取；没有有效质子 hit 时保留 `-999.0`。

### 情况 B：累加所有质子 hit

```cpp
Double_t Energy = 0.0;

for (const TRecoilGAGGHit& hit : recoilGAGG->GetRecoilGAGGHits()) {
    if (hit.ParticleName != "proton") continue;
    if (!std::isfinite(hit.Energy) || hit.Energy <= 0.0) continue;

    Energy += hit.Energy;
}
```

**结果：**`Energy = 80.0`。电子不参与求和；没有有效质子 hit 时为 `0.0`。本例跨两个晶体求和，若要模拟各晶体的独立读出，应按侧别和晶体编号分别累加。

### 情况 C：取能量最大的质子 hit，同时保存晶体与侧别

```cpp
Double_t MaxEnergy = 0.0;
UShort_t CrystalNbr = 0;
std::string Side;

for (const TRecoilGAGGHit& hit : recoilGAGG->GetRecoilGAGGHits()) {
    if (hit.ParticleName != "proton") continue;
    if (!std::isfinite(hit.Energy)) continue;

    if (hit.Energy > MaxEnergy) {
        MaxEnergy = hit.Energy;
        CrystalNbr = hit.CrystalNbr;
        Side = hit.RecoilGAGGType;
    }
}
```

**结果：**`MaxEnergy = 75.0`、`CrystalNbr = 4`、`Side = "Right"`。没有正能量质子 hit 时保持初值；最大值相同时保留先出现的 hit。此段需要 `<string>`。

### 情况 D：只选择一条有效质子 hit 的 Event

```cpp
Int_t ProtonMultiplicity = 0;
Double_t Energy = -999.0;

for (const TRecoilGAGGHit& hit : recoilGAGG->GetRecoilGAGGHits()) {
    if (hit.ParticleName != "proton") continue;
    if (!std::isfinite(hit.Energy) || hit.Energy <= 0.0) continue;

    ++ProtonMultiplicity;
    Energy = hit.Energy;
}

if (ProtonMultiplicity != 1) continue;
// 通过筛选后，再使用 Energy 重建或填谱
```

**结果：**`ProtonMultiplicity = 2`，整个 Event 被跳过。虽然循环结束时 `Energy = 75.0`，它不会进入后续处理。
只有一条有效质子 hit 时通过；没有有效质子 hit 时也跳过。一个质子可能产生多条 hit，因此这不是“只含一个质子”的筛选。
