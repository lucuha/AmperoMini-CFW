# Ampero Response Lab

Ampero Mini のエフェクトを単体で測定する Windows 向けツールです。MIDI/USB接続やファームウェア更新は不要です。Windows PC 内のブラウザと、同じ PC 上の Python プロセスを使います。測定ファイルは外部へ送信しません。

## 準備

事前に [uv](https://docs.astral.sh/uv/getting-started/installation/) を入れてください。Windowsでは PowerShell で次を実行し、インストール後にターミナルを開き直します。

```powershell
winget install --id astral-sh.uv --exact
```

Response Lab の Python 3.12 と依存パッケージは uv が用意します。別途 Python をインストールする必要はありません。

## リポジトリから使う

既存の GNU Free Chain ビルドがあれば使えます。ない場合は、リポジトリのビルドガイドに従い、ルートで次を実行します。

```sh
python Tools/build_firmware.py --tuned-build --chlorine-preview --nam-bank --build-dir build/response-lab
```

リポジトリ版では `Tools/response_lab/Start-Windows.cmd` をダブルクリックするか、別のビルドを使う場合はルートで `Tools\response_lab\Start-Windows.cmd --images "%CD%\build\任意のビルド"` を実行してください。別のビルドの MCU と DSP を混ぜないでください。ターミナルから起動する場合（Windows / Linux）は、リポジトリのルートで次を実行できます。

```sh
uv run --project Tools/response_lab --locked python Tools/response_lab/app.py --images build/response-lab
```

## 配布 ZIP から使う

1. ZIPをすべて展開します。
2. uv をインストールしてから `Start-Windows.cmd` をダブルクリックします。初回は Python と依存パッケージの取得にインターネットが必要です。
3. 終了は黒いウィンドウで Ctrl+C。セットアップ済みの同じフォルダを完全にオフラインで起動するには、そのフォルダで `uv run --managed-python --locked --offline python app.py` を実行します。

自分でビルドしたファームを測る場合は、同一ビルドの非ストリップ版 `MainMCU.elf` と `MainDSP.elf` のあるディレクトリを `--images` に指定できます。パッケージ内のELFは測定専用です。本体には書き込まないでください。

## 操作

- 名前で検索してエフェクトを選び、スライダーか数値欄を変えます。自動測定か「測定」を使用。設定Aの線を固定し、設定Bの線と重ねられます。グラフのカーソルで Hz と dB を確認でき、CSVも保存できます。
- EQ、CAB/IR、ディレイ、リバーブの確認は **インパルス**。リバーブの残響や長いディレイは観測時間を長くしてください。入力に対するFFTレベル（dB）で、短い観測時間では低域の分解能が落ちます。
- 歪み、アンプ、コンプ、ゲート、ピッチ系は **段階サイン波**。入力レベルを変えて比較してください。横軸は入力周波数、縦軸は同じ周波数に残った基本波または全帯域RMSの入力相対レベル。歪みで生じた高調波やピッチ移動後の周波数そのものはこのグラフには分けて表示しません。重いエフェクトは時間がかかるので、まず12点・0.3秒を推奨します。
- 同じ条件の比較には同一測定方式、入力ピーク、観測時間/BPMを使ってください。変調や残響、コンプ等は測定方法によって結果が変わり、固定の伝達関数ではありません。
- 測定できるエフェクトは読み込んだ Free Chain ビルドによります。公開ソース版は44.1 kHzで実行します。CAB/IRには対応するWAVファイルが必要です（純正の係数は同梱されないため、純正音を測るにはそのCABに対応するデータを用意してください）。NAMは本体と同じ形式の48 kHz .namファイルを使用。SoundClone枠は対象外。実機のアナログ回路・入出力・複数エフェクトの連結は含みません。
- パラメータ値は本体Free Chainの生の値です。時間や増幅量への換算は、ファームウェア側の設定に従います。

## 測定速度

段階サイン波は原則最大4周波数を並列測定します。周波数点数、観測時間、ファームウェアの処理ブロック長は変えません。設定変更で不要になった自動測定は中止し、同一条件の直近16件はメモリから再表示します。インパルス測定は内部状態の連続性を保つため、並列化せずブロック転送だけをまとめます。

PCが重くなる場合は `Start-Windows.cmd --workers 2`（並列化なしは `--workers 1`）で起動できます。

