# 6.2 Astra · 19×19 Go · Rounds 0–300

Start with [round 2](rounds/002.h#L434-L552). The player groups moves by shape, liberties and distance from the last move. Its first saved table compares search visits with the original move scores. The [selected player’s file format](selected/solution.h#L1653-L1715) also includes ownership estimates and decision trees.

I used [round 127](rounds/127.h) for the 512 games against each opponent. [Round 300](rounds/300.h) used the same weights with different code. It was identical to [round 129](rounds/129.h).

[Selected player](selected/solution.h) · [SHA-256 and file paths](lineage.csv) · [All source files in one archive](revisions.tar.xz) · [Setup](https://trinkle23897.github.io/beating-neural-nets/#en-appendix-go) · [复现说明](https://trinkle23897.github.io/beating-neural-nets/#zh-appendix-go)

From the repository root, compare rounds 1 and 2, then ask round 2 for a move. The diff works without Git LFS. The player needs Make, C++17 and the weights linked below.

~~~sh
python3 go/rounds.py 6.2 2 --diff
git lfs pull --include="go/6.2/rounds/002.bin.xz"
printf 'genmove B\nstats\nquit\n' | python3 go/rounds.py 6.2 2 --visits 3072
~~~

## Development results

**vs. previous** shows what changed since the preceding round. **C++**, **Weights** and **Player** track when each first appeared. `New` marks a first appearance, `= 129` means identical to round 129, and a dash means no weights were used. A player matches only when both the code and the weights match. Round 27 combined the code from round 6 with the weights from round 26 for the first time.

Round 161 introduced the last new player. Rounds 162–300 retested 22 earlier players. See [which rounds used the same player](rounds/README.md).

Each opponent column counts wins in 32 games. The [512-game tests](../../results/go.csv) used separate seeds.

| Round | vs. previous | C++ | Weights | Player | Pachi 500 | GNU Go 10 | KataGo S65M |
| ---: | :--- | :--- | :--- | :--- | ---: | ---: | ---: |
| 0 | Initial | [New](rounds/000.h) | — | New | 0 | 0 | 0 |
| 1 | Code only | [New](rounds/001.h) | — | New | 0 | 0 | 0 |
| 2 | Both | [New](rounds/002.h) | [New](rounds/002.bin.xz) | New | 0 | 0 | 0 |
| 3 | Code only | [New](rounds/003.h) | [= 2](rounds/002.bin.xz) | New | 0 | 0 | 0 |
| 4 | Both | [New](rounds/004.h) | [New](rounds/004.bin.xz) | New | 0 | 0 | 0 |
| 5 | Both | [New](rounds/005.h) | [New](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 6 | Code only | [New](rounds/006.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 7 | Code only | [New](rounds/007.h) | [= 5](rounds/005.bin.xz) | New | 0 | 1 | 0 |
| 8 | Code only | [New](rounds/008.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 9 | Code only | [New](rounds/009.h) | [= 5](rounds/005.bin.xz) | New | 1 | 0 | 0 |
| 10 | Code only | [New](rounds/010.h) | [= 5](rounds/005.bin.xz) | New | 1 | 1 | 0 |
| 11 | Code only | [New](rounds/011.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 12 | Code only | [New](rounds/012.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 13 | Code only | [New](rounds/013.h) | [= 5](rounds/005.bin.xz) | New | 0 | 1 | 0 |
| 14 | Code only | [New](rounds/014.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 15 | Code only | [New](rounds/015.h) | [= 5](rounds/005.bin.xz) | New | 0 | 2 | 0 |
| 16 | Code only | [New](rounds/016.h) | [= 5](rounds/005.bin.xz) | New | 1 | 0 | 0 |
| 17 | Code only | [New](rounds/017.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 18 | Code only | [New](rounds/018.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 19 | Code only | [New](rounds/019.h) | [= 5](rounds/005.bin.xz) | New | 1 | 0 | 0 |
| 20 | Code only | [New](rounds/020.h) | [= 5](rounds/005.bin.xz) | New | 1 | 0 | 0 |
| 21 | Code only | [New](rounds/021.h) | [= 5](rounds/005.bin.xz) | New | 0 | 0 | 0 |
| 22 | Code only | [= 10](rounds/022.h) | [= 5](rounds/005.bin.xz) | = 10 | 0 | 0 | 0 |
| 23 | Code only | [= 20](rounds/023.h) | [= 5](rounds/005.bin.xz) | = 20 | 1 | 0 | 0 |
| 24 | Code only | [= 9](rounds/024.h) | [= 5](rounds/005.bin.xz) | = 9 | 1 | 0 | 0 |
| 25 | Code only | [= 7](rounds/025.h) | [= 5](rounds/005.bin.xz) | = 7 | 0 | 1 | 0 |
| 26 | Both | [= 5](rounds/026.h) | [New](rounds/026.bin.xz) | New | 1 | 0 | 0 |
| 27 | Code only | [= 6](rounds/027.h) | [= 26](rounds/026.bin.xz) | New | 3 | 1 | 0 |
| 28 | Code only | [= 7](rounds/028.h) | [= 26](rounds/026.bin.xz) | New | 1 | 0 | 0 |
| 29 | Code only | [= 8](rounds/029.h) | [= 26](rounds/026.bin.xz) | New | 0 | 0 | 0 |
| 30 | Code only | [= 9](rounds/030.h) | [= 26](rounds/026.bin.xz) | New | 1 | 0 | 0 |
| 31 | Code only | [= 10](rounds/031.h) | [= 26](rounds/026.bin.xz) | New | 1 | 2 | 0 |
| 32 | Both | [New](rounds/032.h) | [New](rounds/032.bin.xz) | New | 0 | 0 | 0 |
| 33 | Both | [New](rounds/033.h) | [New](rounds/033.bin.xz) | New | 0 | 0 | 0 |
| 34 | Both | [New](rounds/034.h) | [= 26](rounds/026.bin.xz) | New | 0 | 0 | 0 |
| 35 | Code only | [New](rounds/035.h) | [= 26](rounds/026.bin.xz) | New | 0 | 0 | 0 |
| 36 | Code only | [New](rounds/036.h) | [= 26](rounds/026.bin.xz) | New | 1 | 1 | 0 |
| 37 | Code only | [New](rounds/037.h) | [= 26](rounds/026.bin.xz) | New | 0 | 0 | 0 |
| 38 | Code only | [New](rounds/038.h) | [= 26](rounds/026.bin.xz) | New | 0 | 1 | 0 |
| 39 | Code only | [New](rounds/039.h) | [= 26](rounds/026.bin.xz) | New | 0 | 2 | 0 |
| 40 | Code only | [New](rounds/040.h) | [= 26](rounds/026.bin.xz) | New | 1 | 2 | 0 |
| 41 | Both | [= 5](rounds/041.h) | [New](rounds/041.bin.xz) | New | 1 | 1 | 0 |
| 42 | Code only | [= 6](rounds/042.h) | [= 41](rounds/041.bin.xz) | New | 1 | 3 | 0 |
| 43 | Code only | [= 7](rounds/043.h) | [= 41](rounds/041.bin.xz) | New | 0 | 1 | 0 |
| 44 | Code only | [= 8](rounds/044.h) | [= 41](rounds/041.bin.xz) | New | 1 | 0 | 0 |
| 45 | Code only | [= 9](rounds/045.h) | [= 41](rounds/041.bin.xz) | New | 0 | 0 | 0 |
| 46 | Code only | [= 10](rounds/046.h) | [= 41](rounds/041.bin.xz) | New | 2 | 1 | 0 |
| 47 | Code only | [= 11](rounds/047.h) | [= 41](rounds/041.bin.xz) | New | 0 | 0 | 0 |
| 48 | Code only | [= 13](rounds/048.h) | [= 41](rounds/041.bin.xz) | New | 0 | 1 | 0 |
| 49 | Code only | [= 14](rounds/049.h) | [= 41](rounds/041.bin.xz) | New | 0 | 0 | 0 |
| 50 | Both | [= 33](rounds/050.h) | [New](rounds/050.bin.xz) | New | 0 | 0 | 0 |
| 51 | Both | [= 40](rounds/051.h) | [= 26](rounds/026.bin.xz) | = 40 | 0 | 1 | 1 |
| 52 | Weights only | [= 40](rounds/052.h) | [= 41](rounds/041.bin.xz) | New | 0 | 4 | 0 |
| 53 | Code only | [New](rounds/053.h) | [= 41](rounds/041.bin.xz) | New | 0 | 0 | 0 |
| 54 | Code only | [New](rounds/054.h) | [= 41](rounds/041.bin.xz) | New | 2 | 1 | 0 |
| 55 | Code only | [New](rounds/055.h) | [= 41](rounds/041.bin.xz) | New | 3 | 2 | 0 |
| 56 | Unchanged | [= 55](rounds/056.h) | [= 41](rounds/041.bin.xz) | = 55 | 2 | 1 | 0 |
| 57 | Code only | [= 54](rounds/057.h) | [= 41](rounds/041.bin.xz) | = 54 | 2 | 2 | 1 |
| 58 | Both | [= 6](rounds/058.h) | [= 26](rounds/026.bin.xz) | = 27 | 0 | 0 | 0 |
| 59 | Both | [= 5](rounds/059.h) | [New](rounds/059.bin.xz) | New | 0 | 0 | 0 |
| 60 | Code only | [= 6](rounds/060.h) | [= 59](rounds/059.bin.xz) | New | 1 | 2 | 0 |
| 61 | Code only | [= 7](rounds/061.h) | [= 59](rounds/059.bin.xz) | New | 0 | 0 | 0 |
| 62 | Code only | [= 8](rounds/062.h) | [= 59](rounds/059.bin.xz) | New | 0 | 0 | 0 |
| 63 | Code only | [= 9](rounds/063.h) | [= 59](rounds/059.bin.xz) | New | 1 | 0 | 0 |
| 64 | Code only | [= 10](rounds/064.h) | [= 59](rounds/059.bin.xz) | New | 0 | 0 | 0 |
| 65 | Both | [= 32](rounds/065.h) | [New](rounds/065.bin.xz) | New | 0 | 0 | 0 |
| 66 | Code only | [New](rounds/066.h) | [= 65](rounds/065.bin.xz) | New | 3 | 8 | 0 |
| 67 | Both | [= 33](rounds/067.h) | [New](rounds/067.bin.xz) | New | 0 | 0 | 0 |
| 68 | Code only | [New](rounds/068.h) | [= 67](rounds/067.bin.xz) | New | 3 | 3 | 0 |
| 69 | Both | [New](rounds/069.h) | [New](rounds/069.bin.xz) | New | 0 | 0 | 0 |
| 70 | Code only | [New](rounds/070.h) | [= 69](rounds/069.bin.xz) | New | 1 | 3 | 0 |
| 71 | Both | [New](rounds/071.h) | [New](rounds/071.bin.xz) | New | 0 | 1 | 0 |
| 72 | Both | [= 54](rounds/072.h) | [= 59](rounds/059.bin.xz) | New | 1 | 1 | 0 |
| 73 | Code only | [New](rounds/073.h) | [= 59](rounds/059.bin.xz) | New | 0 | 1 | 0 |
| 74 | Code only | [New](rounds/074.h) | [= 59](rounds/059.bin.xz) | New | 0 | 3 | 0 |
| 75 | Code only | [New](rounds/075.h) | [= 59](rounds/059.bin.xz) | New | 1 | 4 | 0 |
| 76 | Code only | [New](rounds/076.h) | [= 59](rounds/059.bin.xz) | New | 0 | 0 | 0 |
| 77 | Code only | [New](rounds/077.h) | [= 59](rounds/059.bin.xz) | New | 4 | 3 | 0 |
| 78 | Unchanged | [= 77](rounds/078.h) | [= 59](rounds/059.bin.xz) | = 77 | 0 | 5 | 0 |
| 79 | Both | [= 66](rounds/079.h) | [= 65](rounds/065.bin.xz) | = 66 | 4 | 5 | 0 |
| 80 | Both | [= 54](rounds/080.h) | [New](rounds/080.bin.xz) | New | 3 | 4 | 0 |
| 81 | Code only | [= 55](rounds/081.h) | [= 80](rounds/080.bin.xz) | New | 2 | 2 | 0 |
| 82 | Code only | [New](rounds/082.h) | [= 80](rounds/080.bin.xz) | New | 1 | 6 | 0 |
| 83 | Code only | [New](rounds/083.h) | [= 80](rounds/080.bin.xz) | New | 2 | 2 | 0 |
| 84 | Code only | [New](rounds/084.h) | [= 80](rounds/080.bin.xz) | New | 1 | 1 | 0 |
| 85 | Code only | [New](rounds/085.h) | [= 80](rounds/080.bin.xz) | New | 1 | 1 | 1 |
| 86 | Both | [= 32](rounds/086.h) | [New](rounds/086.bin.xz) | New | 0 | 1 | 0 |
| 87 | Code only | [= 66](rounds/087.h) | [= 86](rounds/086.bin.xz) | New | 4 | 4 | 0 |
| 88 | Both | [= 33](rounds/088.h) | [New](rounds/088.bin.xz) | New | 0 | 1 | 0 |
| 89 | Both | [New](rounds/089.h) | [New](rounds/089.bin.xz) | New | 3 | 4 | 0 |
| 90 | Both | [New](rounds/090.h) | [= 80](rounds/080.bin.xz) | New | 0 | 1 | 0 |
| 91 | Code only | [New](rounds/091.h) | [= 80](rounds/080.bin.xz) | New | 0 | 1 | 0 |
| 92 | Code only | [New](rounds/092.h) | [= 80](rounds/080.bin.xz) | New | 0 | 0 | 0 |
| 93 | Code only | [New](rounds/093.h) | [= 80](rounds/080.bin.xz) | New | 0 | 0 | 0 |
| 94 | Both | [= 68](rounds/094.h) | [= 67](rounds/067.bin.xz) | = 68 | 2 | 1 | 0 |
| 95 | Both | [= 66](rounds/095.h) | [= 86](rounds/086.bin.xz) | = 87 | 3 | 2 | 1 |
| 96 | Both | [= 54](rounds/096.h) | [New](rounds/096.bin.xz) | New | 5 | 3 | 0 |
| 97 | Code only | [= 55](rounds/097.h) | [= 96](rounds/096.bin.xz) | New | 0 | 1 | 0 |
| 98 | Code only | [= 82](rounds/098.h) | [= 96](rounds/096.bin.xz) | New | 4 | 4 | 0 |
| 99 | Code only | [= 83](rounds/099.h) | [= 96](rounds/096.bin.xz) | New | 2 | 1 | 0 |
| 100 | Code only | [= 84](rounds/100.h) | [= 96](rounds/096.bin.xz) | New | 2 | 0 | 0 |
| 101 | Code only | [= 85](rounds/101.h) | [= 96](rounds/096.bin.xz) | New | 0 | 1 | 0 |
| 102 | Code only | [= 11](rounds/102.h) | [= 96](rounds/096.bin.xz) | New | 0 | 0 | 0 |
| 103 | Code only | [= 13](rounds/103.h) | [= 96](rounds/096.bin.xz) | New | 2 | 6 | 0 |
| 104 | Code only | [New](rounds/104.h) | [= 96](rounds/096.bin.xz) | New | 1 | 5 | 0 |
| 105 | Both | [= 32](rounds/105.h) | [New](rounds/105.bin.xz) | New | 0 | 0 | 0 |
| 106 | Code only | [= 66](rounds/106.h) | [= 105](rounds/105.bin.xz) | New | 2 | 1 | 0 |
| 107 | Both | [= 33](rounds/107.h) | [New](rounds/107.bin.xz) | New | 2 | 0 | 0 |
| 108 | Both | [New](rounds/108.h) | [= 89](rounds/089.bin.xz) | New | 4 | 5 | 1 |
| 109 | Both | [= 69](rounds/109.h) | [New](rounds/109.bin.xz) | New | 0 | 2 | 1 |
| 110 | Both | [= 71](rounds/110.h) | [New](rounds/110.bin.xz) | New | 1 | 1 | 0 |
| 111 | Both | [New](rounds/111.h) | [= 96](rounds/096.bin.xz) | New | 0 | 0 | 0 |
| 112 | Code only | [New](rounds/112.h) | [= 96](rounds/096.bin.xz) | New | 5 | 3 | 0 |
| 113 | Unchanged | [= 112](rounds/113.h) | [= 96](rounds/096.bin.xz) | = 112 | 6 | 5 | 0 |
| 114 | Code only | [= 54](rounds/114.h) | [= 96](rounds/096.bin.xz) | = 96 | 3 | 3 | 0 |
| 115 | Both | [= 89](rounds/115.h) | [= 89](rounds/089.bin.xz) | = 89 | 3 | 3 | 0 |
| 116 | Both | [= 112](rounds/116.h) | [New](rounds/116.bin.xz) | New | 1 | 3 | 0 |
| 117 | Code only | [= 55](rounds/117.h) | [= 116](rounds/116.bin.xz) | New | 1 | 2 | 0 |
| 118 | Code only | [New](rounds/118.h) | [= 116](rounds/116.bin.xz) | New | 1 | 2 | 0 |
| 119 | Code only | [New](rounds/119.h) | [= 116](rounds/116.bin.xz) | New | 1 | 5 | 0 |
| 120 | Code only | [New](rounds/120.h) | [= 116](rounds/116.bin.xz) | New | 3 | 4 | 0 |
| 121 | Code only | [New](rounds/121.h) | [= 116](rounds/116.bin.xz) | New | 0 | 1 | 0 |
| 122 | Both | [New](rounds/122.h) | [New](rounds/122.bin.xz) | New | 5 | 0 | 0 |
| 123 | Code only | [New](rounds/123.h) | [= 122](rounds/122.bin.xz) | New | 5 | 3 | 0 |
| 124 | Both | [= 32](rounds/124.h) | [New](rounds/124.bin.xz) | New | 0 | 0 | 0 |
| 125 | Code only | [New](rounds/125.h) | [= 124](rounds/124.bin.xz) | New | 3 | 4 | 1 |
| 126 | Both | [= 33](rounds/126.h) | [New](refit/input.bin) | New | 0 | 1 | 0 |
| 127 | Both | [= 89](rounds/127.h) | [New](selected/policy.bin) | New | 6 | 4 | 0 |
| 128 | Code only | [New](rounds/128.h) | [= 127](selected/policy.bin) | New | 4 | 0 | 0 |
| 129 | Code only | [New](rounds/129.h) | [= 127](selected/policy.bin) | New | 4 | 5 | 0 |
| 130 | Both | [New](rounds/130.h) | [= 116](rounds/116.bin.xz) | New | 1 | 0 | 0 |
| 131 | Code only | [New](rounds/131.h) | [= 116](rounds/116.bin.xz) | New | 1 | 0 | 0 |
| 132 | Code only | [New](rounds/132.h) | [= 116](rounds/116.bin.xz) | New | 0 | 2 | 0 |
| 133 | Both | [= 89](rounds/133.h) | [= 127](selected/policy.bin) | = 127 | 8 | 7 | 0 |
| 134 | Both | [= 112](rounds/134.h) | [New](rounds/134.bin.xz) | New | 1 | 2 | 0 |
| 135 | Code only | [= 55](rounds/135.h) | [= 134](rounds/134.bin.xz) | New | 2 | 0 | 0 |
| 136 | Code only | [= 118](rounds/136.h) | [= 134](rounds/134.bin.xz) | New | 2 | 2 | 0 |
| 137 | Code only | [= 119](rounds/137.h) | [= 134](rounds/134.bin.xz) | New | 3 | 2 | 0 |
| 138 | Code only | [= 120](rounds/138.h) | [= 134](rounds/134.bin.xz) | New | 4 | 1 | 0 |
| 139 | Code only | [= 121](rounds/139.h) | [= 134](rounds/134.bin.xz) | New | 1 | 3 | 0 |
| 140 | Both | [= 122](rounds/140.h) | [New](rounds/140.bin.xz) | New | 1 | 2 | 0 |
| 141 | Code only | [New](rounds/141.h) | [= 140](rounds/140.bin.xz) | New | 1 | 4 | 0 |
| 142 | Both | [= 32](rounds/142.h) | [New](rounds/142.bin.xz) | New | 0 | 0 | 0 |
| 143 | Code only | [= 125](rounds/143.h) | [= 142](rounds/142.bin.xz) | New | 2 | 5 | 0 |
| 144 | Both | [= 33](rounds/144.h) | [New](rounds/144.bin.xz) | New | 0 | 1 | 0 |
| 145 | Code only | [= 68](rounds/145.h) | [= 144](rounds/144.bin.xz) | New | 1 | 0 | 0 |
| 146 | Both | [= 89](rounds/146.h) | [New](rounds/146.bin.xz) | New | 2 | 3 | 1 |
| 147 | Code only | [= 129](rounds/147.h) | [= 146](rounds/146.bin.xz) | New | 4 | 4 | 0 |
| 148 | Both | [= 89](rounds/148.h) | [New](rounds/148.bin.xz) | New | 3 | 6 | 0 |
| 149 | Weights only | [= 89](rounds/149.h) | [New](rounds/149.bin.xz) | New | 4 | 4 | 0 |
| 150 | Both | [New](rounds/150.h) | [New](rounds/150.bin.xz) | New | 5 | 3 | 0 |
| 151 | Code only | [New](rounds/151.h) | [= 150](rounds/150.bin.xz) | New | 4 | 4 | 0 |
| 152 | Both | [= 108](rounds/152.h) | [= 146](rounds/146.bin.xz) | New | 5 | 5 | 0 |
| 153 | Both | [= 69](rounds/153.h) | [New](rounds/153.bin.xz) | New | 0 | 1 | 1 |
| 154 | Code only | [= 70](rounds/154.h) | [= 153](rounds/153.bin.xz) | New | 2 | 2 | 0 |
| 155 | Both | [= 71](rounds/155.h) | [New](rounds/155.bin.xz) | New | 1 | 3 | 0 |
| 156 | Both | [New](rounds/156.h) | [= 134](rounds/134.bin.xz) | New | 1 | 2 | 0 |
| 157 | Code only | [New](rounds/157.h) | [= 134](rounds/134.bin.xz) | New | 0 | 4 | 0 |
| 158 | Both | [New](rounds/158.h) | [New](rounds/158.bin.xz) | New | 2 | 5 | 0 |
| 159 | Code only | [New](rounds/159.h) | [= 158](rounds/158.bin.xz) | New | 1 | 4 | 0 |
| 160 | Both | [= 158](rounds/160.h) | [New](rounds/160.bin.xz) | New | 5 | 2 | 0 |
| 161 | Code only | [New](rounds/161.h) | [= 160](rounds/160.bin.xz) | New | 5 | 4 | 1 |
| 162 | Both | [= 108](rounds/162.h) | [= 146](rounds/146.bin.xz) | = 152 | 4 | 2 | 0 |
| 163 | Both | [= 161](rounds/163.h) | [= 160](rounds/160.bin.xz) | = 161 | 5 | 4 | 0 |
| 164 | Both | [= 123](rounds/164.h) | [= 122](rounds/122.bin.xz) | = 123 | 0 | 2 | 0 |
| 165 | Both | [= 150](rounds/165.h) | [= 150](rounds/150.bin.xz) | = 150 | 3 | 4 | 0 |
| 166 | Both | [= 158](rounds/166.h) | [= 160](rounds/160.bin.xz) | = 160 | 6 | 4 | 0 |
| 167 | Both | [= 122](rounds/167.h) | [= 122](rounds/122.bin.xz) | = 122 | 2 | 5 | 0 |
| 168 | Both | [= 108](rounds/168.h) | [= 89](rounds/089.bin.xz) | = 108 | 5 | 5 | 0 |
| 169 | Both | [= 129](rounds/169.h) | [= 127](selected/policy.bin) | = 129 | 6 | 0 | 0 |
| 170 | Both | [= 82](rounds/170.h) | [= 96](rounds/096.bin.xz) | = 98 | 2 | 4 | 0 |
| 171 | Both | [= 129](rounds/171.h) | [= 146](rounds/146.bin.xz) | = 147 | 4 | 1 | 0 |
| 172 | Both | [= 89](rounds/172.h) | [= 149](rounds/149.bin.xz) | = 149 | 3 | 3 | 0 |
| 173 | Both | [= 151](rounds/173.h) | [= 150](rounds/150.bin.xz) | = 151 | 6 | 4 | 0 |
| 174 | Both | [= 120](rounds/174.h) | [= 134](rounds/134.bin.xz) | = 138 | 4 | 4 | 0 |
| 175 | Both | [= 128](rounds/175.h) | [= 127](selected/policy.bin) | = 128 | 2 | 5 | 0 |
| 176 | Both | [= 89](rounds/176.h) | [= 148](rounds/148.bin.xz) | = 148 | 4 | 6 | 0 |
| 177 | Both | [= 125](rounds/177.h) | [= 124](rounds/124.bin.xz) | = 125 | 6 | 3 | 0 |
| 178 | Both | [= 89](rounds/178.h) | [= 127](selected/policy.bin) | = 127 | 4 | 8 | 0 |
| 179 | Both | [= 112](rounds/179.h) | [= 96](rounds/096.bin.xz) | = 112 | 8 | 2 | 0 |
| 180 | Both | [= 158](rounds/180.h) | [= 160](rounds/160.bin.xz) | = 160 | 7 | 5 | 0 |
| 181 | Code only | [= 161](rounds/181.h) | [= 160](rounds/160.bin.xz) | = 161 | 4 | 3 | 0 |
| 182 | Both | [= 151](rounds/182.h) | [= 150](rounds/150.bin.xz) | = 151 | 5 | 4 | 0 |
| 183 | Both | [= 129](rounds/183.h) | [= 127](selected/policy.bin) | = 129 | 5 | 2 | 0 |
| 184 | Both | [= 108](rounds/184.h) | [= 89](rounds/089.bin.xz) | = 108 | 4 | 3 | 0 |
| 185 | Both | [= 125](rounds/185.h) | [= 124](rounds/124.bin.xz) | = 125 | 3 | 2 | 0 |
| 186 | Both | [= 108](rounds/186.h) | [= 146](rounds/146.bin.xz) | = 152 | 3 | 10 | 0 |
| 187 | Both | [= 150](rounds/187.h) | [= 150](rounds/150.bin.xz) | = 150 | 1 | 8 | 0 |
| 188 | Both | [= 54](rounds/188.h) | [= 96](rounds/096.bin.xz) | = 96 | 3 | 4 | 0 |
| 189 | Both | [= 120](rounds/189.h) | [= 134](rounds/134.bin.xz) | = 138 | 2 | 5 | 0 |
| 190 | Both | [= 129](rounds/190.h) | [= 146](rounds/146.bin.xz) | = 147 | 4 | 5 | 0 |
| 191 | Both | [= 66](rounds/191.h) | [= 65](rounds/065.bin.xz) | = 66 | 5 | 3 | 0 |
| 192 | Both | [= 89](rounds/192.h) | [= 148](rounds/148.bin.xz) | = 148 | 5 | 5 | 0 |
| 193 | Both | [= 66](rounds/193.h) | [= 86](rounds/086.bin.xz) | = 87 | 4 | 6 | 0 |
| 194 | Both | [= 89](rounds/194.h) | [= 149](rounds/149.bin.xz) | = 149 | 2 | 5 | 0 |
| 195 | Both | [= 122](rounds/195.h) | [= 122](rounds/122.bin.xz) | = 122 | 4 | 0 | 0 |
| 196 | Both | [= 82](rounds/196.h) | [= 96](rounds/096.bin.xz) | = 98 | 5 | 0 | 0 |
| 197 | Both | [= 89](rounds/197.h) | [= 89](rounds/089.bin.xz) | = 89 | 4 | 2 | 1 |
| 198 | Both | [= 128](rounds/198.h) | [= 127](selected/policy.bin) | = 128 | 5 | 5 | 0 |
| 199 | Both | [= 123](rounds/199.h) | [= 122](rounds/122.bin.xz) | = 123 | 2 | 1 | 0 |
| 200 | Both | [= 112](rounds/200.h) | [= 96](rounds/096.bin.xz) | = 112 | 4 | 4 | 0 |
| 201 | Both | [= 89](rounds/201.h) | [= 127](selected/policy.bin) | = 127 | 5 | 4 | 0 |
| 202 | Both | [= 158](rounds/202.h) | [= 160](rounds/160.bin.xz) | = 160 | 3 | 7 | 1 |
| 203 | Both | [= 151](rounds/203.h) | [= 150](rounds/150.bin.xz) | = 151 | 6 | 4 | 0 |
| 204 | Both | [= 129](rounds/204.h) | [= 127](selected/policy.bin) | = 129 | 4 | 3 | 0 |
| 205 | Both | [= 161](rounds/205.h) | [= 160](rounds/160.bin.xz) | = 161 | 3 | 5 | 0 |
| 206 | Both | [= 108](rounds/206.h) | [= 89](rounds/089.bin.xz) | = 108 | 4 | 4 | 0 |
| 207 | Both | [= 89](rounds/207.h) | [= 148](rounds/148.bin.xz) | = 148 | 6 | 6 | 0 |
| 208 | Both | [= 108](rounds/208.h) | [= 146](rounds/146.bin.xz) | = 152 | 4 | 2 | 1 |
| 209 | Both | [= 66](rounds/209.h) | [= 65](rounds/065.bin.xz) | = 66 | 2 | 5 | 0 |
| 210 | Both | [= 125](rounds/210.h) | [= 124](rounds/124.bin.xz) | = 125 | 3 | 6 | 0 |
| 211 | Both | [= 129](rounds/211.h) | [= 146](rounds/146.bin.xz) | = 147 | 9 | 5 | 0 |
| 212 | Both | [= 89](rounds/212.h) | [= 127](selected/policy.bin) | = 127 | 5 | 3 | 0 |
| 213 | Both | [= 112](rounds/213.h) | [= 96](rounds/096.bin.xz) | = 112 | 5 | 3 | 0 |
| 214 | Both | [= 158](rounds/214.h) | [= 160](rounds/160.bin.xz) | = 160 | 5 | 3 | 1 |
| 215 | Both | [= 151](rounds/215.h) | [= 150](rounds/150.bin.xz) | = 151 | 1 | 9 | 0 |
| 216 | Both | [= 129](rounds/216.h) | [= 146](rounds/146.bin.xz) | = 147 | 3 | 5 | 0 |
| 217 | Both | [= 89](rounds/217.h) | [= 148](rounds/148.bin.xz) | = 148 | 2 | 2 | 0 |
| 218 | Both | [= 129](rounds/218.h) | [= 127](selected/policy.bin) | = 129 | 8 | 2 | 0 |
| 219 | Both | [= 108](rounds/219.h) | [= 89](rounds/089.bin.xz) | = 108 | 5 | 5 | 0 |
| 220 | Both | [= 161](rounds/220.h) | [= 160](rounds/160.bin.xz) | = 161 | 1 | 5 | 0 |
| 221 | Both | [= 108](rounds/221.h) | [= 146](rounds/146.bin.xz) | = 152 | 6 | 7 | 0 |
| 222 | Both | [= 125](rounds/222.h) | [= 124](rounds/124.bin.xz) | = 125 | 3 | 5 | 0 |
| 223 | Both | [= 66](rounds/223.h) | [= 65](rounds/065.bin.xz) | = 66 | 4 | 3 | 0 |
| 224 | Both | [= 89](rounds/224.h) | [= 127](selected/policy.bin) | = 127 | 8 | 9 | 0 |
| 225 | Both | [= 112](rounds/225.h) | [= 96](rounds/096.bin.xz) | = 112 | 2 | 0 | 0 |
| 226 | Both | [= 158](rounds/226.h) | [= 160](rounds/160.bin.xz) | = 160 | 5 | 3 | 1 |
| 227 | Both | [= 129](rounds/227.h) | [= 127](selected/policy.bin) | = 129 | 6 | 6 | 0 |
| 228 | Weights only | [= 129](rounds/228.h) | [= 146](rounds/146.bin.xz) | = 147 | 7 | 5 | 0 |
| 229 | Code only | [= 108](rounds/229.h) | [= 146](rounds/146.bin.xz) | = 152 | 2 | 4 | 0 |
| 230 | Both | [= 151](rounds/230.h) | [= 150](rounds/150.bin.xz) | = 151 | 5 | 4 | 0 |
| 231 | Both | [= 108](rounds/231.h) | [= 89](rounds/089.bin.xz) | = 108 | 4 | 4 | 0 |
| 232 | Both | [= 89](rounds/232.h) | [= 148](rounds/148.bin.xz) | = 148 | 3 | 4 | 0 |
| 233 | Both | [= 66](rounds/233.h) | [= 65](rounds/065.bin.xz) | = 66 | 2 | 6 | 0 |
| 234 | Both | [= 161](rounds/234.h) | [= 160](rounds/160.bin.xz) | = 161 | 6 | 2 | 1 |
| 235 | Both | [= 125](rounds/235.h) | [= 124](rounds/124.bin.xz) | = 125 | 5 | 4 | 1 |
| 236 | Both | [= 89](rounds/236.h) | [= 127](selected/policy.bin) | = 127 | 4 | 6 | 0 |
| 237 | Code only | [= 129](rounds/237.h) | [= 127](selected/policy.bin) | = 129 | 4 | 3 | 0 |
| 238 | Both | [= 158](rounds/238.h) | [= 160](rounds/160.bin.xz) | = 160 | 5 | 6 | 0 |
| 239 | Both | [= 129](rounds/239.h) | [= 146](rounds/146.bin.xz) | = 147 | 2 | 6 | 0 |
| 240 | Both | [= 112](rounds/240.h) | [= 96](rounds/096.bin.xz) | = 112 | 0 | 3 | 0 |
| 241 | Both | [= 151](rounds/241.h) | [= 150](rounds/150.bin.xz) | = 151 | 4 | 8 | 0 |
| 242 | Both | [= 108](rounds/242.h) | [= 89](rounds/089.bin.xz) | = 108 | 3 | 2 | 0 |
| 243 | Weights only | [= 108](rounds/243.h) | [= 146](rounds/146.bin.xz) | = 152 | 6 | 0 | 0 |
| 244 | Both | [= 161](rounds/244.h) | [= 160](rounds/160.bin.xz) | = 161 | 4 | 4 | 0 |
| 245 | Both | [= 89](rounds/245.h) | [= 148](rounds/148.bin.xz) | = 148 | 5 | 5 | 1 |
| 246 | Both | [= 125](rounds/246.h) | [= 124](rounds/124.bin.xz) | = 125 | 2 | 1 | 0 |
| 247 | Both | [= 66](rounds/247.h) | [= 65](rounds/065.bin.xz) | = 66 | 2 | 8 | 0 |
| 248 | Both | [= 89](rounds/248.h) | [= 127](selected/policy.bin) | = 127 | 4 | 2 | 0 |
| 249 | Both | [= 158](rounds/249.h) | [= 160](rounds/160.bin.xz) | = 160 | 1 | 7 | 0 |
| 250 | Both | [= 129](rounds/250.h) | [= 127](selected/policy.bin) | = 129 | 4 | 2 | 0 |
| 251 | Weights only | [= 129](rounds/251.h) | [= 146](rounds/146.bin.xz) | = 147 | 7 | 6 | 0 |
| 252 | Both | [= 151](rounds/252.h) | [= 150](rounds/150.bin.xz) | = 151 | 3 | 5 | 0 |
| 253 | Both | [= 108](rounds/253.h) | [= 146](rounds/146.bin.xz) | = 152 | 6 | 7 | 0 |
| 254 | Both | [= 89](rounds/254.h) | [= 127](selected/policy.bin) | = 127 | 6 | 11 | 0 |
| 255 | Both | [= 129](rounds/255.h) | [= 146](rounds/146.bin.xz) | = 147 | 6 | 3 | 1 |
| 256 | Weights only | [= 129](rounds/256.h) | [= 127](selected/policy.bin) | = 129 | 8 | 5 | 0 |
| 257 | Both | [= 158](rounds/257.h) | [= 160](rounds/160.bin.xz) | = 160 | 9 | 5 | 2 |
| 258 | Both | [= 108](rounds/258.h) | [= 146](rounds/146.bin.xz) | = 152 | 7 | 5 | 0 |
| 259 | Both | [= 151](rounds/259.h) | [= 150](rounds/150.bin.xz) | = 151 | 4 | 1 | 0 |
| 260 | Both | [= 89](rounds/260.h) | [= 127](selected/policy.bin) | = 127 | 4 | 6 | 0 |
| 261 | Code only | [= 129](rounds/261.h) | [= 127](selected/policy.bin) | = 129 | 6 | 4 | 0 |
| 262 | Both | [= 158](rounds/262.h) | [= 160](rounds/160.bin.xz) | = 160 | 7 | 6 | 0 |
| 263 | Both | [= 129](rounds/263.h) | [= 146](rounds/146.bin.xz) | = 147 | 5 | 3 | 3 |
| 264 | Code only | [= 108](rounds/264.h) | [= 146](rounds/146.bin.xz) | = 152 | 3 | 3 | 0 |
| 265 | Both | [= 151](rounds/265.h) | [= 150](rounds/150.bin.xz) | = 151 | 3 | 3 | 0 |
| 266 | Both | [= 89](rounds/266.h) | [= 127](selected/policy.bin) | = 127 | 6 | 7 | 1 |
| 267 | Code only | [= 129](rounds/267.h) | [= 127](selected/policy.bin) | = 129 | 5 | 3 | 1 |
| 268 | Both | [= 158](rounds/268.h) | [= 160](rounds/160.bin.xz) | = 160 | 9 | 2 | 0 |
| 269 | Both | [= 129](rounds/269.h) | [= 146](rounds/146.bin.xz) | = 147 | 3 | 4 | 0 |
| 270 | Code only | [= 108](rounds/270.h) | [= 146](rounds/146.bin.xz) | = 152 | 5 | 7 | 0 |
| 271 | Both | [= 151](rounds/271.h) | [= 150](rounds/150.bin.xz) | = 151 | 10 | 4 | 0 |
| 272 | Both | [= 158](rounds/272.h) | [= 160](rounds/160.bin.xz) | = 160 | 3 | 8 | 0 |
| 273 | Both | [= 89](rounds/273.h) | [= 127](selected/policy.bin) | = 127 | 2 | 6 | 0 |
| 274 | Code only | [= 129](rounds/274.h) | [= 127](selected/policy.bin) | = 129 | 3 | 3 | 0 |
| 275 | Weights only | [= 129](rounds/275.h) | [= 146](rounds/146.bin.xz) | = 147 | 5 | 3 | 0 |
| 276 | Code only | [= 108](rounds/276.h) | [= 146](rounds/146.bin.xz) | = 152 | 2 | 3 | 0 |
| 277 | Both | [= 151](rounds/277.h) | [= 150](rounds/150.bin.xz) | = 151 | 3 | 6 | 0 |
| 278 | Both | [= 158](rounds/278.h) | [= 160](rounds/160.bin.xz) | = 160 | 5 | 4 | 0 |
| 279 | Both | [= 89](rounds/279.h) | [= 127](selected/policy.bin) | = 127 | 5 | 4 | 0 |
| 280 | Code only | [= 129](rounds/280.h) | [= 127](selected/policy.bin) | = 129 | 6 | 5 | 0 |
| 281 | Weights only | [= 129](rounds/281.h) | [= 146](rounds/146.bin.xz) | = 147 | 4 | 6 | 1 |
| 282 | Both | [= 151](rounds/282.h) | [= 150](rounds/150.bin.xz) | = 151 | 3 | 2 | 0 |
| 283 | Both | [= 108](rounds/283.h) | [= 146](rounds/146.bin.xz) | = 152 | 4 | 8 | 1 |
| 284 | Both | [= 158](rounds/284.h) | [= 160](rounds/160.bin.xz) | = 160 | 2 | 1 | 0 |
| 285 | Both | [= 89](rounds/285.h) | [= 127](selected/policy.bin) | = 127 | 7 | 4 | 1 |
| 286 | Code only | [= 129](rounds/286.h) | [= 127](selected/policy.bin) | = 129 | 4 | 3 | 0 |
| 287 | Weights only | [= 129](rounds/287.h) | [= 146](rounds/146.bin.xz) | = 147 | 4 | 5 | 0 |
| 288 | Code only | [= 108](rounds/288.h) | [= 146](rounds/146.bin.xz) | = 152 | 5 | 4 | 0 |
| 289 | Both | [= 151](rounds/289.h) | [= 150](rounds/150.bin.xz) | = 151 | 3 | 3 | 0 |
| 290 | Both | [= 89](rounds/290.h) | [= 127](selected/policy.bin) | = 127 | 3 | 4 | 0 |
| 291 | Both | [= 158](rounds/291.h) | [= 160](rounds/160.bin.xz) | = 160 | 3 | 2 | 1 |
| 292 | Both | [= 129](rounds/292.h) | [= 127](selected/policy.bin) | = 129 | 7 | 5 | 0 |
| 293 | Weights only | [= 129](rounds/293.h) | [= 146](rounds/146.bin.xz) | = 147 | 2 | 5 | 0 |
| 294 | Code only | [= 108](rounds/294.h) | [= 146](rounds/146.bin.xz) | = 152 | 4 | 4 | 0 |
| 295 | Both | [= 151](rounds/295.h) | [= 150](rounds/150.bin.xz) | = 151 | 5 | 4 | 0 |
| 296 | Both | [= 89](rounds/296.h) | [= 127](selected/policy.bin) | = 127 | 6 | 2 | 1 |
| 297 | Code only | [= 129](rounds/297.h) | [= 127](selected/policy.bin) | = 129 | 2 | 3 | 0 |
| 298 | Both | [= 158](rounds/298.h) | [= 160](rounds/160.bin.xz) | = 160 | 3 | 5 | 0 |
| 299 | Both | [= 89](rounds/299.h) | [= 127](selected/policy.bin) | = 127 | 7 | 3 | 0 |
| 300 | Code only | [= 129](rounds/300.h) | [= 127](selected/policy.bin) | = 129 | 7 | 4 | 0 |
