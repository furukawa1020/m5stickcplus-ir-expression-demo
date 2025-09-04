# M5StickCPlus 表情＆赤外線送信デモ

## プロジェクト概要
このプロジェクトは、M5StickCPlus（小型IoTデバイス）を使い、液晶画面に様々な表情を描画し、ボタン操作で赤外線信号を送信するArduinoスケッチです。ボタンAを押すことで、表情がランダムに変化し、そのタイミングで赤外線信号（NECフォーマット）を送信します。主にIoTや赤外線リモコンの学習・デモ用途に適しています。

## ファイル構成

### sketch_nov1b.ino
- M5StickCPlus用ライブラリ、赤外線送信ライブラリをインクルード。
- 構造体`Feature`と`Expression`で表情（目・口・眉）のバリエーションを管理。
- `setup()`でデバイス初期化、初期表情表示、赤外線送信準備。
- `loop()`でボタンA押下を検知し、表情変更・アニメーション・赤外線送信を実行。
- `changeExpression()`で表情をランダム生成。
- `displayExpression()`で画面に表情を描画。
- `animateExpressionChange()`で画面の明るさを変化させて表情変更を演出。
- `drawEyes()`, `drawMouth()`, `drawEyebrows()`で各パーツを描画。
- `sendIRSignal()`でNECフォーマットの赤外線信号を送信。

## 使い方
1. M5StickCPlusに書き込む。
2. デバイスのボタンAを押すと、表情が変化し赤外線信号が送信されます。
3. シリアルモニタで動作ログを確認できます。

## 依存ライブラリ
- M5StickCPlus
- IRremoteESP8266

## コミット文（3行要約）
- M5StickCPlusで表情描画と赤外線送信を実装
- ボタンAで表情ランダム変更＆IR信号送信
- 構造体で表情管理、NECフォーマット送信

## 推奨リポジトリ名
**m5stickcplus-ir-expression-demo**
