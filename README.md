# library

[![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=+&color=brightgreen&logo=github)](https://github.com/amesyu/amesyu_library)
[![Actions Status](https://github.com/amesyu/amesyu_library/actions/workflows/verify.yml/badge.svg)](https://github.com/amesyu/amesyu_library/actions/workflows/verify.yml)
![GitHub code size in bytes](https://img.shields.io/github/languages/code-size/lmorinn/library?style=flat-square)
[![amesyu](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fatcoder%2Fjson%2Famesyu)](https://atcoder.jp/users/amesyu)


## 構成

- `src/<category>/*.hpp` : ライブラリ本体 (各ファイルは `#include <bits/stdc++.h>` 込みで単体で include 可能)
- `verify/<category>/*.test.cpp` : [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper) による verify
- [TODO.md](TODO.md) : 実装予定と進捗
- [HISTORY.md](HISTORY.md) : 各機能の最終更新日時と commit 履歴 (CI が自動生成)

## ローカルで verify する

```sh
pip install 'setuptools<81' online-judge-verify-helper
ulimit -s unlimited
oj-verify run verify/tree/lca.test.cpp
```
