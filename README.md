# GameSample01 - DirectX 遊戲專案

## 🎮 專案簡介
這是一個使用 DirectX 11 開發的 2D 遊戲專案，包含完整的遊戲引擎架構。

## 🛠️ 開發環境要求

### 必要軟體
- **Visual Studio 2022** (Community 版本免費)
- **Windows 10/11** (支援 DirectX 11)
- **DirectX 11 SDK** (隨 Visual Studio 2022 自動安裝)

### 系統要求
- Windows 10 或更新版本
- 支援 DirectX 11 的顯示卡
- 至少 4GB RAM

## 🚀 快速開始

### 1. 克隆專案
```bash
git clone [您的 Git 倉庫 URL]
cd GameSample01
```

### 2. 開啟專案
- 雙擊 `GameSample01.sln` 開啟 Visual Studio
- 選擇 `Debug` 或 `Release` 配置
- 選擇 `x64` 平台

### 3. 編譯和執行
- 按 `Ctrl+Shift+B` 編譯專案
- 按 `F5` 執行除錯模式
- 按 `Ctrl+F5` 執行發布模式

## 📁 專案結構

```
GameSample01/
├── 核心引擎/
│   ├── game.cpp/h          # 遊戲主循環
│   ├── scene.cpp/h         # 場景管理
│   ├── direct3d.cpp/h      # DirectX 渲染
│   └── system_timer.cpp/h  # 系統計時器
├── 遊戲物件/
│   ├── player.cpp/h        # 玩家角色
│   ├── enemy.cpp/h         # 敵人
│   ├── boss.cpp/h          # Boss
│   └── bullet.cpp/h        # 子彈系統
├── 音效和圖像/
│   ├── Audio.cpp/h         # 音效系統
│   ├── texture.cpp/h       # 紋理管理
│   └── sprite.cpp/h        # 精靈系統
├── 資源檔案/
│   ├── *.png               # 圖像資源
│   ├── *.wav               # 音效資源
│   └── *.hlsl              # 著色器原始碼
└── 說明文件/
    ├── GameSample01_統合ドキュメント.md  # 統合技術文檔
    └── 操作説明書.md                    # 日文操作說明
```

## 🎮 遊戲操作

### 基本控制
- **移動**: A/D 鍵
- **跳躍**: W, Left Alt, Space 鍵
- **射擊**: 滑鼠左鍵, K 鍵
- **衝刺**: 滑鼠右鍵, L 鍵
- **暫停**: ESC 鍵

### 遊戲特色
- 自動瞄準Boss的曲線子彈系統
- 二段跳躍和限制衝刺機制
- 完整的Boss戰鬥系統
- 暫停、勝利、死亡畫面

## 🔧 協作開發

### Git 工作流程
1. **創建功能分支**
   ```bash
   git checkout -b feature/新功能名稱
   ```

2. **提交變更**
   ```bash
   git add .
   git commit -m "描述變更內容"
   ```

3. **推送到遠端**
   ```bash
   git push origin feature/新功能名稱
   ```

4. **創建 Pull Request**
   - 在 GitHub/GitLab 上創建 PR
   - 等待程式碼審查
   - 合併到主分支

### 編碼規範
- 使用 UTF-8 編碼
- 遵循現有的命名慣例
- 為新功能添加說明文件
- 測試所有變更

## 📝 已知問題和解決方案

### 編碼問題
- 專案已設定 UTF-8 編碼支援
- 中文註解和說明文件正常顯示

### 編譯問題
- 確保使用 Visual Studio 2022 v143 工具集
- 檢查 DirectX 依賴是否正確安裝

## 📚 文檔

### 技術文檔
- **`GameSample01_統合ドキュメント.md`**: 包含所有開發細節和技術實現
- **`操作説明書.md`**: 日文操作說明和遊戲指南

### 主要功能
- 勝利/死亡畫面系統
- Boss攻擊模式改良
- UI位置調整
- HP系統實現
- 編碼問題修復
- 衝刺跳躍機制更新
- 攝影機初始化修復
- 暫停選單實現
- 字體顏色修復
- 選單升級

## 🤝 貢獻指南

1. Fork 專案
2. 創建功能分支
3. 提交變更
4. 推送到分支
5. 創建 Pull Request

## 📄 授權
[在此添加授權資訊]

## 📞 聯絡資訊
[在此添加聯絡方式]
