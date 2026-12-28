
# Equipment Test System｜設備自動化檢測系統

![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B11-blue)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)
![Unit Tests](https://img.shields.io/badge/Unit%20Tests-24%2F24-brightgreen)
![Regression Tests](https://img.shields.io/badge/Regression%20Tests-10%2F10-brightgreen)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

## 1. Project Overview｜專案介紹

本專案使用 C/C++11 開發一套模擬設備自動化檢測系統，
整合設備資料管理、自動化檢測、數據分析、狀態管理、
CSV 檔案讀寫、測試報告匯出及軟體自我測試等功能。

透過物件導向程式設計（OOP）、有限狀態機（FSM）、
位元運算及模組化設計，提升程式的可讀性、可維護性及功能擴充性。

本專案以設備測站軟體及自動化測試系統為應用方向，
模擬設備參數檢測、測試流程控制及異常處理。

---

## 2. Project Highlights｜專案成果

| 項目 | 成果 |
|---|---:|
| 系統操作功能 | 16 項 |
| 程式功能模組 | 7 個 |
| Source Files | 7 個 |
| Header Files | 6 個 |
| FSM 系統狀態 | 5 種 |
| 自動化單元測試 | 24/24 PASS |
| 功能回歸測試 | 10/10 PASS |

---

## 3. Features｜主要功能

| No. | Feature | 功能說明 |
|---:|---|---|
| 1 | Run Test | 執行設備檢測 |
| 2 | Show Report | 顯示檢測報告 |
| 3 | Search Device | 搜尋設備 |
| 4 | Exit | 離開系統 |
| 5 | Update Device | 更新設備參數 |
| 6 | Data Analysis | 設備數據分析 |
| 7 | Add Device | 新增設備 |
| 8 | Delete Device | 刪除設備 |
| 9 | Show Device Status | 顯示設備狀態 |
| 10 | Show System State | 顯示系統狀態 |
| 11 | Reset System State | 重設系統狀態 |
| 12 | Save Devices to CSV | 儲存設備資料 |
| 13 | Load Devices from CSV | 讀取設備資料 |
| 14 | Export Test Report | 匯出檢測報告 |
| 15 | Automatic Test Workflow | 自動化檢測流程 |
| 16 | Run Software Self-Test | 軟體自我測試 |

---

## 4. Technologies｜使用技術

### Programming

- C / C++11
- Object-Oriented Programming (OOP)
- Class and Encapsulation
- Constructor and Getter
- Pointer and Reference
- Structure and Enumeration
- Dynamic Memory Management
- STL Vector and String
- Bitwise Operations

### System Design

- Finite State Machine (FSM)
- Modular Programming
- Automated Test Workflow
- Device Data Management
- CSV File I/O
- Exception Handling
- Input Validation
- Error Handling

### Software Testing

- Unit Testing
- Boundary Value Testing
- Negative Testing
- Regression Testing
- Debugging

---

## 5. System Architecture｜系統架構

### Project Structure

```text
equipment-test-system/
├── main.cpp
├── Device.h
├── Device.cpp
├── TestUtils.h
├── TestUtils.cpp
├── SystemState.h
├── SystemState.cpp
├── Equipment.h
├── Equipment.cpp
├── FileManager.h
├── FileManager.cpp
├── SelfTest.h
├── SelfTest.cpp
├── EquipmentTestSystem.dev
├── screenshots/
├── README.md
└── .gitignore
```

### Module Responsibilities

| Module | Responsibility |
|---|---|
| main | 程式入口、主選單及指令分配 |
| Device | 設備物件、參數管理及檢測邏輯 |
| TestUtils | 檢測判斷、統計分析及旗標操作 |
| SystemState | 系統狀態管理及狀態轉換 |
| Equipment | 設備管理、檢測流程及報告 |
| FileManager | CSV 讀寫、報告匯出及自動化流程 |
| SelfTest | 自動化單元測試及測試結果統計 |

---

## 6. Equipment Test Criteria｜設備檢測標準

| Test Item | PASS Criteria |
|---|---|
| Temperature | 0 ≤ Temperature < 80 °C |
| Voltage | 11.4 ≤ Voltage ≤ 12.6 V |
| Fan Speed | Fan Speed ≥ 1500 RPM |

設備必須同時符合三項檢測標準，
最終檢測結果才會判定為 PASS。

系統可自動統計：

- Total Devices：設備總數
- PASS Count：通過數量
- FAIL Count：失敗數量
- Yield Rate：設備良率
- Average Temperature：平均溫度
- Maximum Temperature：最高溫度
- Minimum Temperature：最低溫度
- Threshold Count：超過指定門檻的設備數量

### Initial Test Results

使用系統預設的五筆模擬設備資料：

| Device | Temperature | Voltage | Fan Speed | Result |
|---|---:|---:|---:|---|
| FAN-A01 | 65.5 | 12.1 | 2500 | PASS |
| FAN-A02 | 82.0 | 12.0 | 2300 | FAIL |
| FAN-A03 | 71.5 | 11.8 | 1800 | PASS |
| FAN-A04 | 90.0 | 13.2 | 1200 | FAIL |
| FAN-A05 | 68.0 | 12.2 | 2000 | PASS |

```text
Total Devices: 5
PASS: 3
FAIL: 2
Average Temperature: 75.4
Max Temperature: 90.0
Yield Rate: 60.00%
```

---

## 7. Finite State Machine｜有限狀態機

系統包含五種狀態：

| State | Description |
|---|---|
| IDLE | 系統待機 |
| INITIALIZING | 設備檢測初始化 |
| TESTING | 執行設備檢測 |
| COMPLETED | 檢測完成 |
| ERROR | 系統錯誤 |

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> INITIALIZING
    INITIALIZING --> TESTING
    INITIALIZING --> ERROR
    TESTING --> COMPLETED
    TESTING --> ERROR
    COMPLETED --> IDLE
    COMPLETED --> INITIALIZING
    ERROR --> IDLE
```

透過 FSM 管理合法的系統狀態轉換，
避免系統在不適當的狀態執行檢測。

若系統進入 ERROR 狀態，
使用者必須重設系統狀態後才能重新執行檢測。

---

## 8. Bitwise Status Management｜位元狀態管理

使用 Bitwise Operations 與 Bit Mask，
透過單一整數儲存多種設備狀態。

| Bit | Flag | Hex Value |
|---:|---|---|
| 0 | POWER_ON | 0x01 |
| 1 | TEMP_ERROR | 0x02 |
| 2 | VOLT_ERROR | 0x04 |
| 3 | FAN_ERROR | 0x08 |
| 4 | TEST_DONE | 0x10 |

### Status Code Examples

| Status Code | Description |
|---|---|
| 0x01 | 設備開啟，尚未檢測 |
| 0x11 | 檢測完成，所有項目通過 |
| 0x13 | 檢測完成，溫度異常 |
| 0x1F | 檢測完成，溫度、電壓及轉速異常 |

系統提供以下旗標操作函式：

- setFlag()
- clearFlag()
- toggleFlag()
- hasFlag()

---

## 9. Automatic Test Workflow｜自動化檢測流程

```mermaid
flowchart TD
    A[Start] --> B[Load CSV File]
    B --> C{Data Valid?}
    C -->|Yes| D[Initialize Test]
    C -->|No| X[Stop Workflow]
    D --> E[Execute Equipment Test]
    E --> F{Test Process Completed?}
    F -->|Yes| G[Generate Test Report]
    F -->|No| X
    G --> H[Export CSV Report]
    H --> I{Export Successful?}
    I -->|Yes| J[Workflow Completed]
    I -->|No| X
```

系統可自動完成設備資料讀取、資料驗證、
設備檢測、結果統計及測試報告匯出。

若流程中發生資料讀取、檢測程序或報告匯出錯誤，
系統將停止後續流程並顯示相關訊息。

設備檢測結果為 FAIL 不等同於系統執行錯誤，
系統仍可正常完成檢測並產生報告。

---

## 10. CSV File Format｜資料格式

### Device Data

File name: `devices.csv`

```csv
ID,Name,Temperature,Voltage,FanSpeed
1001,FAN-A01,65.5,12.1,2500
1002,FAN-A02,82,12,2300
1003,FAN-A03,71.5,11.8,1800
1004,FAN-A04,90,13.2,1200
1005,FAN-A05,68,12.2,2000
```

### Test Report

File name: `test_report.csv`

```csv
ID,Name,Temperature,Voltage,FanSpeed,Result
1001,FAN-A01,65.5,12.1,2500,PASS
1002,FAN-A02,82,12,2300,FAIL
1003,FAN-A03,71.5,11.8,1800,PASS
1004,FAN-A04,90,13.2,1200,FAIL
1005,FAN-A05,68,12.2,2000,PASS
```

### Data Validation

CSV 資料讀取包含以下驗證：

- CSV Header 格式檢查
- 資料欄位數量檢查
- 數值轉換及例外處理
- 重複設備 ID 檢查
- 重複設備名稱檢查
- 設備參數合法性檢查
- 設備數量上限檢查

資料會先存入暫存 Vector，
確認所有資料合法後才更新正式設備資料，
避免讀取失敗時破壞原本的設備資料。

---

## 11. Build and Run｜編譯與執行

### Development Environment

- Operating System: Windows
- IDE: Dev-C++ 5.11
- Compiler: GCC / MinGW
- Language Standard: C++11

### Method 1: Command Line

下載或解壓縮專案後，
進入 equipment-test-system 專案根目錄。

使用以下指令編譯：

```bash
g++ -std=c++11 -Wall -Wextra main.cpp Device.cpp TestUtils.cpp SystemState.cpp Equipment.cpp FileManager.cpp SelfTest.cpp -o Equipment.exe
```

Windows PowerShell 執行：

```powershell
.\Equipment.exe
```

### Method 2: Dev-C++

1. 開啟 EquipmentTestSystem.dev。
2. 確認七個 Source Files 皆已加入專案。
3. 若檔案未加入，請手動加入所有 .cpp 檔案。
4. 確認 C++ 編譯參數包含 -std=c++11。
5. 按下 F11 編譯並執行程式。

若 IDE 專案設定無法直接使用，
建議採用 Method 1 進行編譯。

### Quick Start

首次執行程式後，可依序操作：

```text
1  - Run Test
2  - Show Report
12 - Save Devices to CSV
14 - Export Test Report
16 - Run Software Self-Test
```

若要執行完整自動化檢測流程，
請先使用選單 12 建立 devices.csv，
再使用選單 15 執行 Automatic Test Workflow。

CSV 檔案將依程式執行時的工作目錄進行讀寫。

---

## 12. Software Testing｜軟體測試

### Automated Unit Tests

系統內建 24 筆自動化單元測試案例。

| Test Category | Test Cases | Passed |
|---|---:|---:|
| Temperature | 7 | 7 |
| Voltage | 7 | 7 |
| Fan Speed | 5 | 5 |
| Bitwise Flags | 5 | 5 |
| Total | 24 | 24 |

### Self-Test Results

```text
===== Software Self-Test =====

Total Cases: 24
PASS: 24
FAIL: 0
Pass Rate: 100.00%
Overall Result: PASS
```

### Regression Testing

完成多檔案模組化重構後，
執行以下十項功能回歸測試。

| Test ID | Test Description | Result |
|---|---|---|
| TC01 | 多檔案編譯 | PASS |
| TC02 | 主選單功能確認 | PASS |
| TC03 | 設備檢測及報告 | PASS |
| TC04 | 設備搜尋 | PASS |
| TC05 | 參數更新及數據分析 | PASS |
| TC06 | 設備新增及刪除 | PASS |
| TC07 | FSM 及設備狀態管理 | PASS |
| TC08 | CSV 資料儲存及讀取 | PASS |
| TC09 | 報告匯出及自動化檢測 | PASS |
| TC10 | 軟體自我測試及資料獨立性 | PASS |

### Test Summary

- Automated Unit Tests: 24/24 PASS
- Regression Tests: 10/10 PASS
- Multi-file Compilation: PASS

以上結果為專案開發期間的本機測試紀錄，
不代表已涵蓋所有可能的使用情境。

---

## 13. Screenshots｜系統執行畫面

系統操作及執行畫面可參考：

[View Screenshots](./screenshots/)

---

## 14. Development Process｜開發歷程

本專案透過 19 天、規劃共 38 小時的
C/C++ 專案導向學習計畫逐步開發。

| Stage | Development Focus |
|---|---|
| Day 1–4 | C 語言基礎、函式及選單 |
| Day 5–8 | 指標、Struct 及設備資料管理 |
| Day 9–10 | 動態記憶體及設備新增刪除 |
| Day 11–12 | Bitwise 及 FSM |
| Day 13–14 | C++ Class、Vector 及 String |
| Day 15–16 | CSV 檔案處理及自動化流程 |
| Day 17 | 自動化單元測試 |
| Day 18 | 模組化重構及回歸測試 |
| Day 19 | 專案成果及作品集整理 |

---

## 15. Limitations｜專案限制

- 目前使用模擬設備資料，尚未串接實體硬體。
- 使用 Console 操作介面，尚未開發 GUI。
- 尚未整合 Serial Port、TCP/IP 等設備通訊協定。
- 目前使用 CSV 管理資料，尚未整合資料庫。
- CSV 解析採簡化格式，未支援完整引號跳脫規則。
- 現有測試案例尚未涵蓋所有可能的使用情境。
- 本專案為引導式學習作品，並非正式產線部署系統。

---

## 16. Future Improvements｜未來擴充方向

- 串接實體設備及感測器
- 整合 Serial Port、TCP/IP 等通訊協定
- 開發圖形化操作介面（GUI）
- 即時設備數據監控
- 可自訂檢測門檻及參數
- 資料庫整合
- 系統操作紀錄及錯誤日誌
- 擴充自動化測試案例
- 導入 CI/CD 自動化建置及測試

---

## 17. Author｜作者

**Cathleen Kuo**

Biomedical Engineering, M.S.

Personal Software Engineering Project

GitHub: [Cathleenfan](https://github.com/Cathleenfan)
