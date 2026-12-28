
# Equipment Test System

設備自動化檢測系統

## 1. Project Overview｜專案介紹

本專案使用 C/C++ 開發一套模擬設備自動化檢測系統，
整合設備資料管理、自動化檢測、數據分析、狀態管理、
CSV 檔案讀寫及軟體自我測試等功能。

透過模組化設計、物件導向程式設計及有限狀態機，
提升程式的可讀性、可維護性及功能擴充性。

## 2. Features｜主要功能

系統提供以下 16 項選單功能：

1. Run Test：執行設備檢測
2. Show Report：顯示檢測報告
3. Search Device：搜尋設備
4. Exit：離開系統
5. Update Device：更新設備參數
6. Data Analysis：設備數據分析
7. Add Device：新增設備
8. Delete Device：刪除設備
9. Show Device Status：顯示設備狀態
10. Show System State：顯示系統狀態
11. Reset System State：重設系統狀態
12. Save Devices to CSV：儲存設備資料
13. Load Devices from CSV：讀取設備資料
14. Export Test Report：匯出檢測報告
15. Automatic Test Workflow：自動化檢測流程
16. Run Software Self-Test：軟體自我測試

## 3. Technologies｜使用技術

- C / C++11
- Object-Oriented Programming (OOP)
- Class and Encapsulation
- Constructor and Getter
- Pointer and Reference
- Structure and Enumeration
- STL Vector and String
- Bitwise Operations
- Finite State Machine (FSM)
- CSV File I/O
- Exception Handling
- Input Validation
- Unit Testing
- Boundary Value Testing
- Regression Testing
- Modular Programming

## 4. System Architecture｜系統架構

### Project Structure

    EquipmentTestSystem/
    ├── src/
    │   ├── main.cpp
    │   ├── Device.h
    │   ├── Device.cpp
    │   ├── TestUtils.h
    │   ├── TestUtils.cpp
    │   ├── SystemState.h
    │   ├── SystemState.cpp
    │   ├── Equipment.h
    │   ├── Equipment.cpp
    │   ├── FileManager.h
    │   ├── FileManager.cpp
    │   ├── SelfTest.h
    │   └── SelfTest.cpp
    ├── EquipmentTestSystem.dev
    ├── README.md
    └── .gitignore

### Module Responsibilities

| Module | Responsibility |
|---|---|
| main | 程式入口、主選單及指令分配 |
| Device | 設備物件、參數管理及設備檢測 |
| TestUtils | 檢測判斷、統計分析及旗標操作 |
| SystemState | 系統狀態管理及狀態轉換 |
| Equipment | 設備管理、檢測流程及報告 |
| FileManager | CSV 讀寫、報告匯出及自動化流程 |
| SelfTest | 軟體單元測試及結果統計 |

## 5. Equipment Test Criteria｜設備檢測標準

| Test Item | PASS Criteria |
|---|---|
| Temperature | 0 <= Temperature < 80 °C |
| Voltage | 11.4 <= Voltage <= 12.6 V |
| Fan Speed | Fan Speed >= 1500 RPM |

設備必須同時符合三項檢測標準，
最終檢測結果才會判定為 PASS。

系統可統計設備檢測結果、通過數量、
失敗數量、良率及相關數據。

## 6. Finite State Machine｜有限狀態機

系統包含五種狀態：

- IDLE：待機
- INITIALIZING：初始化
- TESTING：檢測中
- COMPLETED：檢測完成
- ERROR：系統錯誤

正常檢測流程：

    IDLE
      |
      v
    INITIALIZING
      |
      v
    TESTING
      |
      v
    COMPLETED

初始化或檢測過程發生系統錯誤時，
系統會進入 ERROR 狀態。

使用者必須重設系統狀態後，才能重新執行檢測。

## 7. Automatic Test Workflow｜自動化檢測流程

    Load CSV File
          |
          v
    Validate Device Data
          |
          v
    Initialize Test
          |
          v
    Execute Equipment Test
          |
          v
    Generate Test Report
          |
          v
    Export CSV Report

系統可讀取 CSV 設備資料、自動執行檢測、
顯示檢測結果並匯出報告。

若流程中發生資料讀取、檢測或報告匯出錯誤，
系統將停止後續流程並顯示相關訊息。

## 8. CSV File Format｜資料格式

### Device Data

檔案名稱：devices.csv

    ID,Name,Temperature,Voltage,FanSpeed
    1001,FAN-A01,65.5,12.1,2500
    1002,FAN-A02,82,12,2300
    1003,FAN-A03,71.5,11.8,1800
    1004,FAN-A04,90,13.2,1200
    1005,FAN-A05,68,12.2,2000

### Test Report

檔案名稱：test_report.csv

    ID,Name,Temperature,Voltage,FanSpeed,Result
    1001,FAN-A01,65.5,12.1,2500,PASS
    1002,FAN-A02,82,12,2300,FAIL
    1003,FAN-A03,71.5,11.8,1800,PASS
    1004,FAN-A04,90,13.2,1200,FAIL
    1005,FAN-A05,68,12.2,2000,PASS

## 9. Build and Run｜編譯與執行

### Development Environment

- Operating System: Windows
- IDE: Dev-C++ 5.11
- Compiler: GCC / MinGW
- Language Standard: C++11

### Method 1: Dev-C++

1. 開啟 EquipmentTestSystem.dev。
2. 確認所有 Source Files 已加入專案。
3. 確認 C++ 編譯參數包含 -std=c++11。
4. 按下 F11 編譯並執行程式。
5. 依照主選單選擇需要的功能。

### Method 2: Command Line

進入 src 資料夾後執行：

    g++ -std=c++11 -Wall -Wextra main.cpp Device.cpp TestUtils.cpp SystemState.cpp Equipment.cpp FileManager.cpp SelfTest.cpp -o Equipment.exe

Windows PowerShell 執行：

    .\Equipment.exe

CSV 檔案將依程式執行時的工作目錄進行讀寫。

## 10. Software Testing｜軟體測試

系統內建 24 筆自動化單元測試案例。

| Test Category | Test Cases |
|---|---:|
| Temperature | 7 |
| Voltage | 7 |
| Fan Speed | 5 |
| Bitwise Flags | 5 |
| Total | 24 |

### Day 17 Test Results

- Total Cases: 24
- PASS: 24
- FAIL: 0
- Pass Rate: 100%
- Overall Result: PASS

Day 17 版本另完成 10 項功能驗收測試，
包含錯誤偵測、測試資料獨立性及重複執行測試，
全部通過。

### Day 18 Refactoring

- 完成程式模組化拆分
- 7 個 Source Files
- 6 個 Header Files
- 多檔案編譯成功
- 主選單正常顯示
- 重構後回歸測試：10/10 PASS
- 自動化單元測試：24/24 PASS
- 測試通過率：100%
- GCC 獨立編譯驗證：0 Errors、0 Warnings

## 11. Limitations｜專案限制

- 目前使用模擬設備資料，尚未串接實體硬體。
- 使用 Console 操作介面，尚未開發 GUI。
- 尚未整合 Serial Port、TCP/IP 等設備通訊協定。
- 目前使用 CSV 管理資料，尚未整合資料庫。
- CSV 解析採簡化格式，未支援完整引號跳脫規則。
- 現有測試案例尚未涵蓋所有可能的使用情境。

## 12. Future Improvements｜未來擴充方向

- 串接實體設備及感測器
- 整合設備通訊協定
- 開發圖形化操作介面
- 即時設備數據監控
- 檢測參數設定功能
- 資料庫整合
- 系統操作紀錄及錯誤日誌
- 擴充自動化測試案例

## 13. Author｜作者

Cathleen Kuo

Biomedical Engineering, M.S.

Personal Software Engineering Project
