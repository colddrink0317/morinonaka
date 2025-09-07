# PowerShell 問題修復指南

## 問題診斷

您的 PowerShell 環境存在以下常見問題：

1. **執行政策過於嚴格** - 無法執行 .ps1 腳本
2. **編碼問題** - 中文顯示亂碼
3. **Visual Studio 環境未設定** - 無法編譯 C++ 專案
4. **路徑檢查卡住** - 某些檔案系統操作會卡住

## 解決方案

### 1. 修正執行政策
```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser -Force
```

### 2. 修正編碼問題
```powershell
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
chcp 65001
```

### 3. 使用簡化編譯腳本

#### 方法一：使用批次檔（推薦）
```cmd
.\simple_compile.bat
```

#### 方法二：使用 PowerShell 腳本
```powershell
.\quick_compile.ps1
.\quick_compile.ps1 -Run  # 編譯後直接運行
```

### 4. 避免路徑檢查問題

**問題原因：**
- PowerShell 的 `Get-ChildItem` 在某些情況下會卡住
- 特別是當檔案系統有權限問題或路徑過長時

**解決方案：**
- 使用批次檔進行路徑檢查
- 直接嘗試編譯，不預先檢查路徑
- 使用 `Test-Path` 替代 `Get-ChildItem`

## 使用指南

### 快速開始
1. 開啟 PowerShell
2. 切換到專案目錄：`cd プロジェクト`
3. 執行：`.\simple_compile.bat`

### 如果批次檔也失敗
1. 手動開啟 Visual Studio
2. 開啟 `GameSample01.sln`
3. 按 `Ctrl+Shift+B` 編譯
4. 按 `F5` 運行

### 常見錯誤解決

#### 錯誤：找不到 cl.exe
**解決方案：**
- 執行 `simple_compile.bat` 來設定 Visual Studio 環境
- 或手動開啟 "Developer Command Prompt for VS 2022"

#### 錯誤：編碼亂碼
**解決方案：**
```powershell
chcp 65001
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
```

#### 錯誤：執行政策限制
**解決方案：**
```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser -Force
```

## 檔案說明

- `simple_compile.bat` - 簡化的批次編譯腳本
- `quick_compile.ps1` - 快速 PowerShell 編譯腳本
- `fix_powershell.ps1` - PowerShell 問題修復腳本
- `compile.bat` - 原始編譯腳本
- `compile.ps1` - 原始 PowerShell 編譯腳本

## 建議

1. **優先使用批次檔** - 更穩定，不會有 PowerShell 執行政策問題
2. **避免複雜的路徑檢查** - 直接嘗試編譯更可靠
3. **使用 Visual Studio** - 最穩定的編譯方式
4. **定期更新 PowerShell** - 使用最新版本避免已知問題

## 聯絡支援

如果問題持續存在，請提供：
1. PowerShell 版本：`$PSVersionTable`
2. 錯誤訊息截圖
3. 使用的編譯腳本名稱
4. 系統環境資訊
