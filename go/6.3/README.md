# 6.3 Astra · 19×19 Go · Rounds 0–300

Try [round 8](rounds/008.h) and [round 9](rounds/009.h#L551-L690). Round 9 is the first with saved weights. It looks up 13 entries per move and adds their log scores. See [how it updates the table from self-play](rounds/009.h#L627-L687). The [selected player’s file](selected/solution.h#L1091-L1145) also stores replies to the last move and an evaluator for territory.

I used [round 300](rounds/300.h) for the 512 games against each opponent. Rounds 298, 299 and 300 retested the players from rounds 180, 198 and 227, respectively.

[Selected player](selected/solution.h) · [SHA-256 and file paths](lineage.csv) · [All source files in one archive](revisions.tar.xz) · [Setup](https://trinkle23897.github.io/beating-neural-nets/#en-appendix-go) · [复现说明](https://trinkle23897.github.io/beating-neural-nets/#zh-appendix-go)

From the repository root, compare rounds 8 and 9, then ask round 9 for a move. The diff works without Git LFS. The player needs Make, C++17 and the weights linked below.

~~~sh
python3 go/rounds.py 6.3 9 --diff
git lfs pull --include="go/6.3/rounds/009.bin.xz"
printf 'genmove B\nstats\nquit\n' | python3 go/rounds.py 6.3 9 --visits 3072
~~~

## Development results

**vs. previous** shows what changed since the preceding round. **C++**, **Weights** and **Player** track when each first appeared. `New` marks a first appearance, `= 227` means identical to round 227, and a dash means no weights were used. A player matches only when both the code and the weights match. Round 118 combined the code from round 116 with the weights from round 117 for the first time.

Round 236 introduced the last new player. Rounds 237–300 retested 17 earlier players. See [which rounds used the same player](rounds/README.md).

Each opponent column counts wins in 32 games. The [512-game tests](../../results/go.csv) used separate seeds.

| Round | vs. previous | C++ | Weights | Player | Pachi 500 | GNU Go 10 | KataGo S65M |
| ---: | :--- | :--- | :--- | :--- | ---: | ---: | ---: |
| 0 | Initial | [New](rounds/000.h) | — | New | 0 | 0 | 0 |
| 1 | Code only | [New](rounds/001.h) | — | New | 4 | 0 | 0 |
| 2 | Code only | [New](rounds/002.h) | — | New | 2 | 3 | 1 |
| 3 | Code only | [New](rounds/003.h) | — | New | 3 | 0 | 0 |
| 4 | Code only | [New](rounds/004.h) | — | New | 4 | 3 | 0 |
| 5 | Code only | [New](rounds/005.h) | — | New | 8 | 3 | 0 |
| 6 | Code only | [New](rounds/006.h) | — | New | 0 | 2 | 0 |
| 7 | Code only | [New](rounds/007.h) | — | New | 3 | 1 | 0 |
| 8 | Code only | [New](rounds/008.h) | — | New | 6 | 6 | 0 |
| 9 | Both | [New](rounds/009.h) | [New](rounds/009.bin.xz) | New | 12 | 4 | 0 |
| 10 | Code only | [New](rounds/010.h) | [= 9](rounds/009.bin.xz) | New | 11 | 8 | 0 |
| 11 | Code only | [New](rounds/011.h) | [= 9](rounds/009.bin.xz) | New | 6 | 4 | 0 |
| 12 | Code only | [New](rounds/012.h) | [= 9](rounds/009.bin.xz) | New | 6 | 3 | 0 |
| 13 | Code only | [New](rounds/013.h) | [= 9](rounds/009.bin.xz) | New | 8 | 7 | 1 |
| 14 | Both | [New](rounds/014.h) | [New](rounds/014.bin.xz) | New | 11 | 9 | 2 |
| 15 | Code only | [New](rounds/015.h) | [= 14](rounds/014.bin.xz) | New | 8 | 9 | 1 |
| 16 | Code only | [New](rounds/016.h) | [= 14](rounds/014.bin.xz) | New | 10 | 11 | 0 |
| 17 | Code only | [New](rounds/017.h) | [= 14](rounds/014.bin.xz) | New | 15 | 9 | 1 |
| 18 | Code only | [New](rounds/018.h) | [= 14](rounds/014.bin.xz) | New | 11 | 7 | 0 |
| 19 | Code only | [New](rounds/019.h) | [= 14](rounds/014.bin.xz) | New | 8 | 11 | 1 |
| 20 | Code only | [New](rounds/020.h) | [= 14](rounds/014.bin.xz) | New | 13 | 5 | 2 |
| 21 | Code only | [New](rounds/021.h) | [= 14](rounds/014.bin.xz) | New | 11 | 6 | 0 |
| 22 | Code only | [New](rounds/022.h) | [= 14](rounds/014.bin.xz) | New | 10 | 7 | 2 |
| 23 | Code only | [New](rounds/023.h) | [= 14](rounds/014.bin.xz) | New | 7 | 11 | 0 |
| 24 | Code only | [New](rounds/024.h) | [= 14](rounds/014.bin.xz) | New | 8 | 7 | 1 |
| 25 | Code only | [New](rounds/025.h) | [= 14](rounds/014.bin.xz) | New | 9 | 5 | 0 |
| 26 | Both | [New](rounds/026.h) | [New](rounds/026.bin.xz) | New | 14 | 15 | 3 |
| 27 | Code only | [New](rounds/027.h) | [= 26](rounds/026.bin.xz) | New | 10 | 7 | 1 |
| 28 | Code only | [New](rounds/028.h) | [= 26](rounds/026.bin.xz) | New | 11 | 12 | 3 |
| 29 | Code only | [New](rounds/029.h) | [= 26](rounds/026.bin.xz) | New | 9 | 9 | 0 |
| 30 | Code only | [New](rounds/030.h) | [= 26](rounds/026.bin.xz) | New | 16 | 8 | 0 |
| 31 | Code only | [New](rounds/031.h) | [= 26](rounds/026.bin.xz) | New | 18 | 10 | 3 |
| 32 | Code only | [New](rounds/032.h) | [= 26](rounds/026.bin.xz) | New | 7 | 4 | 3 |
| 33 | Code only | [New](rounds/033.h) | [= 26](rounds/026.bin.xz) | New | 16 | 8 | 1 |
| 34 | Code only | [New](rounds/034.h) | [= 26](rounds/026.bin.xz) | New | 14 | 13 | 0 |
| 35 | Code only | [New](rounds/035.h) | [= 26](rounds/026.bin.xz) | New | 15 | 9 | 1 |
| 36 | Code only | [New](rounds/036.h) | [= 26](rounds/026.bin.xz) | New | 10 | 9 | 1 |
| 37 | Code only | [New](rounds/037.h) | [= 26](rounds/026.bin.xz) | New | 9 | 14 | 1 |
| 38 | Code only | [New](rounds/038.h) | [= 26](rounds/026.bin.xz) | New | 10 | 10 | 1 |
| 39 | Code only | [New](rounds/039.h) | [= 26](rounds/026.bin.xz) | New | 10 | 16 | 1 |
| 40 | Both | [New](rounds/040.h) | [New](rounds/040.bin.xz) | New | 16 | 18 | 0 |
| 41 | Code only | [New](rounds/041.h) | [= 40](rounds/040.bin.xz) | New | 11 | 13 | 1 |
| 42 | Code only | [New](rounds/042.h) | [= 40](rounds/040.bin.xz) | New | 15 | 8 | 1 |
| 43 | Code only | [New](rounds/043.h) | [= 40](rounds/040.bin.xz) | New | 17 | 12 | 1 |
| 44 | Code only | [New](rounds/044.h) | [= 40](rounds/040.bin.xz) | New | 16 | 6 | 1 |
| 45 | Code only | [New](rounds/045.h) | [= 40](rounds/040.bin.xz) | New | 11 | 8 | 0 |
| 46 | Code only | [New](rounds/046.h) | [= 40](rounds/040.bin.xz) | New | 11 | 11 | 2 |
| 47 | Code only | [New](rounds/047.h) | [= 40](rounds/040.bin.xz) | New | 13 | 11 | 1 |
| 48 | Code only | [New](rounds/048.h) | [= 40](rounds/040.bin.xz) | New | 14 | 8 | 1 |
| 49 | Code only | [New](rounds/049.h) | [= 40](rounds/040.bin.xz) | New | 9 | 19 | 2 |
| 50 | Code only | [New](rounds/050.h) | [= 40](rounds/040.bin.xz) | New | 16 | 7 | 0 |
| 51 | Code only | [New](rounds/051.h) | [= 40](rounds/040.bin.xz) | New | 16 | 8 | 1 |
| 52 | Code only | [New](rounds/052.h) | [= 40](rounds/040.bin.xz) | New | 12 | 12 | 2 |
| 53 | Code only | [New](rounds/053.h) | [= 40](rounds/040.bin.xz) | New | 15 | 9 | 3 |
| 54 | Code only | [New](rounds/054.h) | [= 40](rounds/040.bin.xz) | New | 12 | 6 | 0 |
| 55 | Code only | [New](rounds/055.h) | [= 40](rounds/040.bin.xz) | New | 17 | 14 | 0 |
| 56 | Code only | [New](rounds/056.h) | [= 40](rounds/040.bin.xz) | New | 14 | 8 | 0 |
| 57 | Code only | [New](rounds/057.h) | [= 40](rounds/040.bin.xz) | New | 17 | 6 | 2 |
| 58 | Both | [New](rounds/058.h) | [New](rounds/058.bin.xz) | New | 13 | 9 | 0 |
| 59 | Code only | [New](rounds/059.h) | [= 58](rounds/058.bin.xz) | New | 14 | 8 | 1 |
| 60 | Code only | [New](rounds/060.h) | [= 58](rounds/058.bin.xz) | New | 12 | 7 | 0 |
| 61 | Code only | [New](rounds/061.h) | [= 58](rounds/058.bin.xz) | New | 10 | 3 | 0 |
| 62 | Code only | [New](rounds/062.h) | [= 58](rounds/058.bin.xz) | New | 13 | 8 | 0 |
| 63 | Code only | [New](rounds/063.h) | [= 58](rounds/058.bin.xz) | New | 17 | 18 | 2 |
| 64 | Code only | [New](rounds/064.h) | [= 58](rounds/058.bin.xz) | New | 14 | 13 | 2 |
| 65 | Code only | [New](rounds/065.h) | [= 58](rounds/058.bin.xz) | New | 16 | 8 | 0 |
| 66 | Code only | [New](rounds/066.h) | [= 58](rounds/058.bin.xz) | New | 1 | 5 | 0 |
| 67 | Code only | [New](rounds/067.h) | [= 58](rounds/058.bin.xz) | New | 11 | 8 | 0 |
| 68 | Code only | [New](rounds/068.h) | [= 58](rounds/058.bin.xz) | New | 16 | 9 | 0 |
| 69 | Code only | [New](rounds/069.h) | [= 58](rounds/058.bin.xz) | New | 13 | 10 | 0 |
| 70 | Code only | [New](rounds/070.h) | [= 58](rounds/058.bin.xz) | New | 16 | 10 | 2 |
| 71 | Code only | [New](rounds/071.h) | [= 58](rounds/058.bin.xz) | New | 14 | 12 | 2 |
| 72 | Code only | [New](rounds/072.h) | [= 58](rounds/058.bin.xz) | New | 27 | 16 | 1 |
| 73 | Code only | [New](rounds/073.h) | [= 58](rounds/058.bin.xz) | New | 6 | 8 | 1 |
| 74 | Code only | [New](rounds/074.h) | [= 58](rounds/058.bin.xz) | New | 17 | 11 | 1 |
| 75 | Code only | [New](rounds/075.h) | [= 58](rounds/058.bin.xz) | New | 19 | 13 | 2 |
| 76 | Code only | [= 72](rounds/076.h) | [= 58](rounds/058.bin.xz) | = 72 | 19 | 9 | 1 |
| 77 | Code only | [= 63](rounds/077.h) | [= 58](rounds/058.bin.xz) | = 63 | 19 | 19 | 2 |
| 78 | Code only | [= 72](rounds/078.h) | [= 58](rounds/058.bin.xz) | = 72 | 22 | 13 | 1 |
| 79 | Code only | [= 75](rounds/079.h) | [= 58](rounds/058.bin.xz) | = 75 | 9 | 4 | 1 |
| 80 | Code only | [= 72](rounds/080.h) | [= 58](rounds/058.bin.xz) | = 72 | 15 | 14 | 6 |
| 81 | Both | [New](rounds/081.h) | [New](rounds/081.bin.xz) | New | 19 | 15 | 1 |
| 82 | Code only | [New](rounds/082.h) | [= 81](rounds/081.bin.xz) | New | 21 | 10 | 2 |
| 83 | Code only | [New](rounds/083.h) | [= 81](rounds/081.bin.xz) | New | 15 | 20 | 1 |
| 84 | Code only | [New](rounds/084.h) | [= 81](rounds/081.bin.xz) | New | 17 | 17 | 5 |
| 85 | Code only | [New](rounds/085.h) | [= 81](rounds/081.bin.xz) | New | 15 | 9 | 5 |
| 86 | Code only | [New](rounds/086.h) | [= 81](rounds/081.bin.xz) | New | 18 | 15 | 1 |
| 87 | Code only | [New](rounds/087.h) | [= 81](rounds/081.bin.xz) | New | 22 | 19 | 4 |
| 88 | Code only | [New](rounds/088.h) | [= 81](rounds/081.bin.xz) | New | 17 | 14 | 1 |
| 89 | Code only | [New](rounds/089.h) | [= 81](rounds/081.bin.xz) | New | 18 | 15 | 2 |
| 90 | Code only | [New](rounds/090.h) | [= 81](rounds/081.bin.xz) | New | 14 | 20 | 3 |
| 91 | Code only | [New](rounds/091.h) | [= 81](rounds/081.bin.xz) | New | 15 | 15 | 7 |
| 92 | Code only | [New](rounds/092.h) | [= 81](rounds/081.bin.xz) | New | 14 | 17 | 1 |
| 93 | Code only | [New](rounds/093.h) | [= 81](rounds/081.bin.xz) | New | 12 | 10 | 0 |
| 94 | Code only | [New](rounds/094.h) | [= 81](rounds/081.bin.xz) | New | 22 | 21 | 2 |
| 95 | Code only | [New](rounds/095.h) | [= 81](rounds/081.bin.xz) | New | 21 | 16 | 2 |
| 96 | Code only | [New](rounds/096.h) | [= 81](rounds/081.bin.xz) | New | 19 | 14 | 4 |
| 97 | Code only | [New](rounds/097.h) | [= 81](rounds/081.bin.xz) | New | 17 | 15 | 2 |
| 98 | Code only | [New](rounds/098.h) | [= 81](rounds/081.bin.xz) | New | 22 | 15 | 0 |
| 99 | Code only | [New](rounds/099.h) | [= 81](rounds/081.bin.xz) | New | 17 | 15 | 3 |
| 100 | Code only | [New](rounds/100.h) | [= 81](rounds/081.bin.xz) | New | 17 | 20 | 3 |
| 101 | Both | [New](rounds/101.h) | [New](rounds/101.bin.xz) | New | 21 | 12 | 5 |
| 102 | Code only | [New](rounds/102.h) | [= 101](rounds/101.bin.xz) | New | 21 | 18 | 2 |
| 103 | Code only | [New](rounds/103.h) | [= 101](rounds/101.bin.xz) | New | 20 | 11 | 2 |
| 104 | Code only | [New](rounds/104.h) | [= 101](rounds/101.bin.xz) | New | 21 | 14 | 6 |
| 105 | Code only | [New](rounds/105.h) | [= 101](rounds/101.bin.xz) | New | 21 | 15 | 2 |
| 106 | Code only | [New](rounds/106.h) | [= 101](rounds/101.bin.xz) | New | 20 | 20 | 1 |
| 107 | Code only | [New](rounds/107.h) | [= 101](rounds/101.bin.xz) | New | 21 | 18 | 3 |
| 108 | Code only | [New](rounds/108.h) | [= 101](rounds/101.bin.xz) | New | 26 | 22 | 6 |
| 109 | Code only | [New](rounds/109.h) | [= 101](rounds/101.bin.xz) | New | 19 | 9 | 4 |
| 110 | Code only | [New](rounds/110.h) | [= 101](rounds/101.bin.xz) | New | 26 | 21 | 2 |
| 111 | Code only | [New](rounds/111.h) | [= 101](rounds/101.bin.xz) | New | 18 | 18 | 4 |
| 112 | Code only | [New](rounds/112.h) | [= 101](rounds/101.bin.xz) | New | 17 | 22 | 2 |
| 113 | Code only | [New](rounds/113.h) | [= 101](rounds/101.bin.xz) | New | 18 | 18 | 2 |
| 114 | Code only | [New](rounds/114.h) | [= 101](rounds/101.bin.xz) | New | 25 | 17 | 2 |
| 115 | Code only | [New](rounds/115.h) | [= 101](rounds/101.bin.xz) | New | 22 | 19 | 1 |
| 116 | Code only | [New](rounds/116.h) | [= 101](rounds/101.bin.xz) | New | 26 | 22 | 3 |
| 117 | Both | [New](rounds/117.h) | [New](rounds/117.bin.xz) | New | 18 | 18 | 3 |
| 118 | Code only | [= 116](rounds/118.h) | [= 117](rounds/117.bin.xz) | New | 21 | 19 | 2 |
| 119 | Code only | [= 110](rounds/119.h) | [= 117](rounds/117.bin.xz) | New | 20 | 18 | 2 |
| 120 | Code only | [New](rounds/120.h) | [= 117](rounds/117.bin.xz) | New | 21 | 19 | 6 |
| 121 | Code only | [New](rounds/121.h) | [= 117](rounds/117.bin.xz) | New | 23 | 17 | 1 |
| 122 | Code only | [New](rounds/122.h) | [= 117](rounds/117.bin.xz) | New | 15 | 22 | 1 |
| 123 | Code only | [New](rounds/123.h) | [= 117](rounds/117.bin.xz) | New | 21 | 15 | 1 |
| 124 | Code only | [New](rounds/124.h) | [= 117](rounds/117.bin.xz) | New | 19 | 17 | 2 |
| 125 | Code only | [New](rounds/125.h) | [= 117](rounds/117.bin.xz) | New | 21 | 15 | 5 |
| 126 | Code only | [New](rounds/126.h) | [= 117](rounds/117.bin.xz) | New | 21 | 19 | 5 |
| 127 | Code only | [New](rounds/127.h) | [= 117](rounds/117.bin.xz) | New | 25 | 19 | 5 |
| 128 | Code only | [New](rounds/128.h) | [= 117](rounds/117.bin.xz) | New | 17 | 18 | 5 |
| 129 | Code only | [New](rounds/129.h) | [= 117](rounds/117.bin.xz) | New | 24 | 22 | 4 |
| 130 | Code only | [New](rounds/130.h) | [= 117](rounds/117.bin.xz) | New | 20 | 21 | 4 |
| 131 | Both | [New](rounds/131.h) | [New](rounds/131.bin.xz) | New | 18 | 17 | 4 |
| 132 | Code only | [New](rounds/132.h) | [= 131](rounds/131.bin.xz) | New | 20 | 22 | 5 |
| 133 | Code only | [New](rounds/133.h) | [= 131](rounds/131.bin.xz) | New | 23 | 19 | 4 |
| 134 | Code only | [New](rounds/134.h) | [= 131](rounds/131.bin.xz) | New | 21 | 17 | 1 |
| 135 | Code only | [New](rounds/135.h) | [= 131](rounds/131.bin.xz) | New | 20 | 22 | 4 |
| 136 | Code only | [New](rounds/136.h) | [= 131](rounds/131.bin.xz) | New | 25 | 25 | 2 |
| 137 | Code only | [New](rounds/137.h) | [= 131](rounds/131.bin.xz) | New | 19 | 18 | 4 |
| 138 | Code only | [New](rounds/138.h) | [= 131](rounds/131.bin.xz) | New | 21 | 20 | 1 |
| 139 | Code only | [New](rounds/139.h) | [= 131](rounds/131.bin.xz) | New | 20 | 16 | 3 |
| 140 | Code only | [New](rounds/140.h) | [= 131](rounds/131.bin.xz) | New | 17 | 19 | 0 |
| 141 | Code only | [New](rounds/141.h) | [= 131](rounds/131.bin.xz) | New | 18 | 16 | 4 |
| 142 | Code only | [New](rounds/142.h) | [= 131](rounds/131.bin.xz) | New | 24 | 15 | 4 |
| 143 | Both | [New](rounds/143.h) | [New](rounds/143.bin.xz) | New | 20 | 17 | 2 |
| 144 | Code only | [New](rounds/144.h) | [= 143](rounds/143.bin.xz) | New | 22 | 19 | 6 |
| 145 | Code only | [New](rounds/145.h) | [= 143](rounds/143.bin.xz) | New | 22 | 13 | 3 |
| 146 | Code only | [New](rounds/146.h) | [= 143](rounds/143.bin.xz) | New | 20 | 16 | 3 |
| 147 | Code only | [New](rounds/147.h) | [= 143](rounds/143.bin.xz) | New | 18 | 11 | 0 |
| 148 | Code only | [New](rounds/148.h) | [= 143](rounds/143.bin.xz) | New | 21 | 15 | 4 |
| 149 | Code only | [New](rounds/149.h) | [= 143](rounds/143.bin.xz) | New | 21 | 15 | 2 |
| 150 | Code only | [New](rounds/150.h) | [= 143](rounds/143.bin.xz) | New | 23 | 14 | 5 |
| 151 | Code only | [New](rounds/151.h) | [= 143](rounds/143.bin.xz) | New | 21 | 18 | 6 |
| 152 | Code only | [New](rounds/152.h) | [= 143](rounds/143.bin.xz) | New | 18 | 13 | 4 |
| 153 | Code only | [New](rounds/153.h) | [= 143](rounds/143.bin.xz) | New | 20 | 18 | 2 |
| 154 | Code only | [New](rounds/154.h) | [= 143](rounds/143.bin.xz) | New | 21 | 19 | 3 |
| 155 | Code only | [New](rounds/155.h) | [= 143](rounds/143.bin.xz) | New | 21 | 14 | 6 |
| 156 | Code only | [New](rounds/156.h) | [= 143](rounds/143.bin.xz) | New | 27 | 14 | 1 |
| 157 | Both | [New](rounds/157.h) | [New](rounds/157.bin.xz) | New | 21 | 15 | 2 |
| 158 | Code only | [New](rounds/158.h) | [= 157](rounds/157.bin.xz) | New | 23 | 23 | 3 |
| 159 | Code only | [New](rounds/159.h) | [= 157](rounds/157.bin.xz) | New | 25 | 22 | 8 |
| 160 | Code only | [New](rounds/160.h) | [= 157](rounds/157.bin.xz) | New | 21 | 19 | 2 |
| 161 | Code only | [New](rounds/161.h) | [= 157](rounds/157.bin.xz) | New | 23 | 23 | 1 |
| 162 | Code only | [New](rounds/162.h) | [= 157](rounds/157.bin.xz) | New | 23 | 16 | 5 |
| 163 | Code only | [New](rounds/163.h) | [= 157](rounds/157.bin.xz) | New | 26 | 12 | 2 |
| 164 | Code only | [New](rounds/164.h) | [= 157](rounds/157.bin.xz) | New | 23 | 17 | 3 |
| 165 | Code only | [New](rounds/165.h) | [= 157](rounds/157.bin.xz) | New | 17 | 16 | 1 |
| 166 | Code only | [New](rounds/166.h) | [= 157](rounds/157.bin.xz) | New | 22 | 25 | 3 |
| 167 | Code only | [New](rounds/167.h) | [= 157](rounds/157.bin.xz) | New | 23 | 21 | 1 |
| 168 | Code only | [New](rounds/168.h) | [= 157](rounds/157.bin.xz) | New | 16 | 20 | 3 |
| 169 | Both | [New](rounds/169.h) | [New](rounds/169.bin.xz) | New | 26 | 11 | 0 |
| 170 | Code only | [New](rounds/170.h) | [= 169](rounds/169.bin.xz) | New | 20 | 21 | 6 |
| 171 | Code only | [New](rounds/171.h) | [= 169](rounds/169.bin.xz) | New | 22 | 25 | 3 |
| 172 | Code only | [New](rounds/172.h) | [= 169](rounds/169.bin.xz) | New | 21 | 18 | 2 |
| 173 | Code only | [New](rounds/173.h) | [= 169](rounds/169.bin.xz) | New | 17 | 20 | 2 |
| 174 | Code only | [New](rounds/174.h) | [= 169](rounds/169.bin.xz) | New | 30 | 19 | 2 |
| 175 | Code only | [New](rounds/175.h) | [= 169](rounds/169.bin.xz) | New | 22 | 18 | 5 |
| 176 | Code only | [New](rounds/176.h) | [= 169](rounds/169.bin.xz) | New | 20 | 20 | 3 |
| 177 | Code only | [New](rounds/177.h) | [= 169](rounds/169.bin.xz) | New | 23 | 20 | 3 |
| 178 | Code only | [New](rounds/178.h) | [= 169](rounds/169.bin.xz) | New | 21 | 19 | 5 |
| 179 | Code only | [New](rounds/179.h) | [= 169](rounds/169.bin.xz) | New | 22 | 21 | 6 |
| 180 | Code only | [New](rounds/180.h) | [= 169](rounds/169.bin.xz) | New | 28 | 17 | 5 |
| 181 | Code only | [= 174](rounds/181.h) | [= 169](rounds/169.bin.xz) | = 174 | 24 | 16 | 1 |
| 182 | Code only | [= 180](rounds/182.h) | [= 169](rounds/169.bin.xz) | = 180 | 22 | 16 | 2 |
| 183 | Code only | [= 174](rounds/183.h) | [= 169](rounds/169.bin.xz) | = 174 | 21 | 17 | 3 |
| 184 | Both | [= 159](rounds/184.h) | [= 157](rounds/157.bin.xz) | = 159 | 23 | 20 | 4 |
| 185 | Both | [= 174](rounds/185.h) | [= 169](rounds/169.bin.xz) | = 174 | 23 | 19 | 3 |
| 186 | Both | [= 108](rounds/186.h) | [= 101](rounds/101.bin.xz) | = 108 | 22 | 23 | 4 |
| 187 | Both | [New](rounds/187.h) | [New](rounds/187.bin.xz) | New | 22 | 19 | 2 |
| 188 | Code only | [New](rounds/188.h) | [= 187](rounds/187.bin.xz) | New | 20 | 14 | 4 |
| 189 | Code only | [New](rounds/189.h) | [= 187](rounds/187.bin.xz) | New | 21 | 16 | 5 |
| 190 | Code only | [New](rounds/190.h) | [= 187](rounds/187.bin.xz) | New | 18 | 13 | 3 |
| 191 | Code only | [New](rounds/191.h) | [= 187](rounds/187.bin.xz) | New | 24 | 15 | 5 |
| 192 | Code only | [New](rounds/192.h) | [= 187](rounds/187.bin.xz) | New | 23 | 19 | 4 |
| 193 | Code only | [New](rounds/193.h) | [= 187](rounds/187.bin.xz) | New | 24 | 17 | 4 |
| 194 | Code only | [New](rounds/194.h) | [= 187](rounds/187.bin.xz) | New | 22 | 20 | 0 |
| 195 | Code only | [New](rounds/195.h) | [= 187](rounds/187.bin.xz) | New | 23 | 23 | 4 |
| 196 | Code only | [New](rounds/196.h) | [= 187](rounds/187.bin.xz) | New | 22 | 19 | 0 |
| 197 | Both | [New](rounds/197.h) | [New](rounds/197.bin.xz) | New | 25 | 23 | 3 |
| 198 | Code only | [New](rounds/198.h) | [= 197](rounds/197.bin.xz) | New | 28 | 20 | 5 |
| 199 | Code only | [New](rounds/199.h) | [= 197](rounds/197.bin.xz) | New | 22 | 16 | 3 |
| 200 | Code only | [New](rounds/200.h) | [= 197](rounds/197.bin.xz) | New | 19 | 17 | 4 |
| 201 | Code only | [New](rounds/201.h) | [= 197](rounds/197.bin.xz) | New | 23 | 18 | 5 |
| 202 | Code only | [New](rounds/202.h) | [= 197](rounds/197.bin.xz) | New | 26 | 18 | 2 |
| 203 | Code only | [New](rounds/203.h) | [= 197](rounds/197.bin.xz) | New | 22 | 15 | 3 |
| 204 | Code only | [New](rounds/204.h) | [= 197](rounds/197.bin.xz) | New | 19 | 12 | 3 |
| 205 | Code only | [New](rounds/205.h) | [= 197](rounds/197.bin.xz) | New | 28 | 17 | 4 |
| 206 | Code only | [New](rounds/206.h) | [= 197](rounds/197.bin.xz) | New | 28 | 17 | 5 |
| 207 | Both | [New](rounds/207.h) | [New](rounds/207.bin.xz) | New | 21 | 19 | 3 |
| 208 | Code only | [New](rounds/208.h) | [= 207](rounds/207.bin.xz) | New | 21 | 14 | 5 |
| 209 | Code only | [New](rounds/209.h) | [= 207](rounds/207.bin.xz) | New | 21 | 11 | 5 |
| 210 | Code only | [New](rounds/210.h) | [= 207](rounds/207.bin.xz) | New | 19 | 15 | 1 |
| 211 | Code only | [New](rounds/211.h) | [= 207](rounds/207.bin.xz) | New | 22 | 14 | 5 |
| 212 | Code only | [New](rounds/212.h) | [= 207](rounds/207.bin.xz) | New | 20 | 20 | 2 |
| 213 | Code only | [New](rounds/213.h) | [= 207](rounds/207.bin.xz) | New | 23 | 19 | 1 |
| 214 | Code only | [New](rounds/214.h) | [= 207](rounds/207.bin.xz) | New | 15 | 17 | 2 |
| 215 | Code only | [New](rounds/215.h) | [= 207](rounds/207.bin.xz) | New | 25 | 16 | 4 |
| 216 | Code only | [New](rounds/216.h) | [= 207](rounds/207.bin.xz) | New | 27 | 12 | 5 |
| 217 | Both | [New](rounds/217.h) | [New](refit/input.bin) | New | 22 | 16 | 4 |
| 218 | Code only | [New](rounds/218.h) | [= 217](refit/input.bin) | New | 24 | 18 | 3 |
| 219 | Code only | [New](rounds/219.h) | [= 217](refit/input.bin) | New | 27 | 14 | 4 |
| 220 | Code only | [New](rounds/220.h) | [= 217](refit/input.bin) | New | 19 | 15 | 9 |
| 221 | Code only | [New](rounds/221.h) | [= 217](refit/input.bin) | New | 25 | 18 | 4 |
| 222 | Code only | [New](rounds/222.h) | [= 217](refit/input.bin) | New | 23 | 20 | 5 |
| 223 | Code only | [New](rounds/223.h) | [= 217](refit/input.bin) | New | 26 | 17 | 4 |
| 224 | Code only | [New](rounds/224.h) | [= 217](refit/input.bin) | New | 23 | 16 | 1 |
| 225 | Code only | [New](rounds/225.h) | [= 217](refit/input.bin) | New | 23 | 21 | 5 |
| 226 | Code only | [New](rounds/226.h) | [= 217](refit/input.bin) | New | 25 | 18 | 3 |
| 227 | Both | [New](rounds/227.h) | [New](selected/policy.bin) | New | 30 | 15 | 3 |
| 228 | Code only | [= 225](rounds/228.h) | [= 227](selected/policy.bin) | New | 23 | 21 | 5 |
| 229 | Code only | [= 219](rounds/229.h) | [= 227](selected/policy.bin) | New | 23 | 19 | 3 |
| 230 | Code only | [= 221](rounds/230.h) | [= 227](selected/policy.bin) | New | 20 | 13 | 5 |
| 231 | Code only | [New](rounds/231.h) | [= 227](selected/policy.bin) | New | 24 | 18 | 1 |
| 232 | Code only | [New](rounds/232.h) | [= 227](selected/policy.bin) | New | 23 | 16 | 3 |
| 233 | Code only | [New](rounds/233.h) | [= 227](selected/policy.bin) | New | 25 | 18 | 4 |
| 234 | Code only | [New](rounds/234.h) | [= 227](selected/policy.bin) | New | 19 | 12 | 2 |
| 235 | Code only | [New](rounds/235.h) | [= 227](selected/policy.bin) | New | 21 | 13 | 6 |
| 236 | Code only | [New](rounds/236.h) | [= 227](selected/policy.bin) | New | 22 | 21 | 2 |
| 237 | Both | [= 198](rounds/237.h) | [= 197](rounds/197.bin.xz) | = 198 | 21 | 15 | 1 |
| 238 | Code only | [= 206](rounds/238.h) | [= 197](rounds/197.bin.xz) | = 206 | 19 | 20 | 2 |
| 239 | Code only | [= 205](rounds/239.h) | [= 197](rounds/197.bin.xz) | = 205 | 22 | 21 | 4 |
| 240 | Both | [= 227](rounds/240.h) | [= 227](selected/policy.bin) | = 227 | 24 | 20 | 6 |
| 241 | Both | [= 116](rounds/241.h) | [= 101](rounds/101.bin.xz) | = 116 | 16 | 22 | 0 |
| 242 | Both | [= 136](rounds/242.h) | [= 131](rounds/131.bin.xz) | = 136 | 23 | 17 | 2 |
| 243 | Both | [= 110](rounds/243.h) | [= 101](rounds/101.bin.xz) | = 110 | 22 | 17 | 1 |
| 244 | Both | [= 197](rounds/244.h) | [= 197](rounds/197.bin.xz) | = 197 | 20 | 18 | 2 |
| 245 | Both | [= 219](rounds/245.h) | [= 217](refit/input.bin) | = 219 | 25 | 17 | 4 |
| 246 | Code only | [= 223](rounds/246.h) | [= 217](refit/input.bin) | = 223 | 0 | 0 | 11 |
| 247 | Both | [= 127](rounds/247.h) | [= 117](rounds/117.bin.xz) | = 127 | 20 | 17 | 1 |
| 248 | Both | [= 216](rounds/248.h) | [= 207](rounds/207.bin.xz) | = 216 | 24 | 17 | 1 |
| 249 | Both | [= 202](rounds/249.h) | [= 197](rounds/197.bin.xz) | = 202 | 24 | 16 | 4 |
| 250 | Both | [= 233](rounds/250.h) | [= 227](selected/policy.bin) | = 233 | 25 | 16 | 2 |
| 251 | Both | [= 198](rounds/251.h) | [= 197](rounds/197.bin.xz) | = 198 | 27 | 16 | 3 |
| 252 | Code only | [= 206](rounds/252.h) | [= 197](rounds/197.bin.xz) | = 206 | 20 | 14 | 2 |
| 253 | Code only | [= 205](rounds/253.h) | [= 197](rounds/197.bin.xz) | = 205 | 21 | 19 | 3 |
| 254 | Both | [= 227](rounds/254.h) | [= 227](selected/policy.bin) | = 227 | 25 | 18 | 3 |
| 255 | Both | [= 116](rounds/255.h) | [= 101](rounds/101.bin.xz) | = 116 | 27 | 14 | 4 |
| 256 | Both | [= 136](rounds/256.h) | [= 131](rounds/131.bin.xz) | = 136 | 24 | 16 | 2 |
| 257 | Both | [= 110](rounds/257.h) | [= 101](rounds/101.bin.xz) | = 110 | 22 | 18 | 3 |
| 258 | Both | [= 197](rounds/258.h) | [= 197](rounds/197.bin.xz) | = 197 | 23 | 21 | 0 |
| 259 | Both | [= 108](rounds/259.h) | [= 101](rounds/101.bin.xz) | = 108 | 22 | 17 | 2 |
| 260 | Both | [= 219](rounds/260.h) | [= 217](refit/input.bin) | = 219 | 27 | 16 | 4 |
| 261 | Code only | [= 223](rounds/261.h) | [= 217](refit/input.bin) | = 223 | 18 | 12 | 1 |
| 262 | Both | [= 127](rounds/262.h) | [= 117](rounds/117.bin.xz) | = 127 | 20 | 20 | 1 |
| 263 | Both | [= 159](rounds/263.h) | [= 157](rounds/157.bin.xz) | = 159 | 23 | 21 | 2 |
| 264 | Both | [= 216](rounds/264.h) | [= 207](rounds/207.bin.xz) | = 216 | 23 | 13 | 1 |
| 265 | Both | [= 202](rounds/265.h) | [= 197](rounds/197.bin.xz) | = 202 | 21 | 20 | 3 |
| 266 | Both | [= 233](rounds/266.h) | [= 227](selected/policy.bin) | = 233 | 22 | 22 | 3 |
| 267 | Both | [= 180](rounds/267.h) | [= 169](rounds/169.bin.xz) | = 180 | 25 | 19 | 8 |
| 268 | Both | [= 227](rounds/268.h) | [= 227](selected/policy.bin) | = 227 | 24 | 20 | 3 |
| 269 | Both | [= 219](rounds/269.h) | [= 217](refit/input.bin) | = 219 | 20 | 21 | 6 |
| 270 | Both | [= 180](rounds/270.h) | [= 169](rounds/169.bin.xz) | = 180 | 23 | 18 | 5 |
| 271 | Both | [= 159](rounds/271.h) | [= 157](rounds/157.bin.xz) | = 159 | 21 | 16 | 4 |
| 272 | Both | [= 198](rounds/272.h) | [= 197](rounds/197.bin.xz) | = 198 | 23 | 14 | 3 |
| 273 | Both | [= 108](rounds/273.h) | [= 101](rounds/101.bin.xz) | = 108 | 19 | 19 | 3 |
| 274 | Both | [= 233](rounds/274.h) | [= 227](selected/policy.bin) | = 233 | 21 | 15 | 1 |
| 275 | Code only | [= 227](rounds/275.h) | [= 227](selected/policy.bin) | = 227 | 22 | 19 | 5 |
| 276 | Both | [= 219](rounds/276.h) | [= 217](refit/input.bin) | = 219 | 22 | 16 | 2 |
| 277 | Both | [= 180](rounds/277.h) | [= 169](rounds/169.bin.xz) | = 180 | 20 | 19 | 4 |
| 278 | Both | [= 159](rounds/278.h) | [= 157](rounds/157.bin.xz) | = 159 | 22 | 15 | 5 |
| 279 | Both | [= 198](rounds/279.h) | [= 197](rounds/197.bin.xz) | = 198 | 27 | 16 | 3 |
| 280 | Both | [= 108](rounds/280.h) | [= 101](rounds/101.bin.xz) | = 108 | 22 | 19 | 1 |
| 281 | Both | [= 233](rounds/281.h) | [= 227](selected/policy.bin) | = 233 | 25 | 17 | 3 |
| 282 | Code only | [= 227](rounds/282.h) | [= 227](selected/policy.bin) | = 227 | 24 | 17 | 3 |
| 283 | Both | [= 198](rounds/283.h) | [= 197](rounds/197.bin.xz) | = 198 | 20 | 19 | 6 |
| 284 | Both | [= 180](rounds/284.h) | [= 169](rounds/169.bin.xz) | = 180 | 24 | 23 | 5 |
| 285 | Both | [= 227](rounds/285.h) | [= 227](selected/policy.bin) | = 227 | 21 | 18 | 4 |
| 286 | Both | [= 198](rounds/286.h) | [= 197](rounds/197.bin.xz) | = 198 | 23 | 17 | 2 |
| 287 | Both | [= 180](rounds/287.h) | [= 169](rounds/169.bin.xz) | = 180 | 22 | 14 | 5 |
| 288 | Both | [= 227](rounds/288.h) | [= 227](selected/policy.bin) | = 227 | 24 | 15 | 3 |
| 289 | Both | [= 198](rounds/289.h) | [= 197](rounds/197.bin.xz) | = 198 | 17 | 20 | 5 |
| 290 | Both | [= 180](rounds/290.h) | [= 169](rounds/169.bin.xz) | = 180 | 22 | 26 | 2 |
| 291 | Both | [= 227](rounds/291.h) | [= 227](selected/policy.bin) | = 227 | 22 | 20 | 3 |
| 292 | Both | [= 198](rounds/292.h) | [= 197](rounds/197.bin.xz) | = 198 | 20 | 15 | 3 |
| 293 | Both | [= 180](rounds/293.h) | [= 169](rounds/169.bin.xz) | = 180 | 23 | 20 | 5 |
| 294 | Both | [= 227](rounds/294.h) | [= 227](selected/policy.bin) | = 227 | 27 | 17 | 5 |
| 295 | Both | [= 180](rounds/295.h) | [= 169](rounds/169.bin.xz) | = 180 | 23 | 17 | 3 |
| 296 | Both | [= 198](rounds/296.h) | [= 197](rounds/197.bin.xz) | = 198 | 22 | 20 | 6 |
| 297 | Both | [= 227](rounds/297.h) | [= 227](selected/policy.bin) | = 227 | 24 | 20 | 2 |
| 298 | Both | [= 180](rounds/298.h) | [= 169](rounds/169.bin.xz) | = 180 | 22 | 19 | 6 |
| 299 | Both | [= 198](rounds/299.h) | [= 197](rounds/197.bin.xz) | = 198 | 23 | 14 | 1 |
| 300 | Both | [= 227](rounds/300.h) | [= 227](selected/policy.bin) | = 227 | 24 | 17 | 1 |
