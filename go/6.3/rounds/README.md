# 6.3 Astra · 19×19 Go · Repeated players

[All 301 rounds with changes, downloads and results](../README.md#development-results)

Every round has its own C++ file, from [000.h](000.h) to [300.h](300.h). Weights start at round 9. When a round reuses weights, its numbered `.bin` or `.bin.xz` file links to the original. The [round index](../lineage.csv) points directly to the Git LFS files.

The 301 evaluations used 221 distinct C++ sources and 17 distinct weight files in 226 combinations. Round 236 introduced the last new player. Rounds 237–300 retested 17 earlier players.

Each row groups rounds with identical C++ source and identical uncompressed weights. All other players were tested only once.

| First round | Same player tested again in |
| ---: | :--- |
| [63](063.h) | [77](077.h) |
| [72](072.h) | [76](076.h), [78](078.h), [80](080.h) |
| [75](075.h) | [79](079.h) |
| [108](108.h) | [186](186.h), [259](259.h), [273](273.h), [280](280.h) |
| [110](110.h) | [243](243.h), [257](257.h) |
| [116](116.h) | [241](241.h), [255](255.h) |
| [127](127.h) | [247](247.h), [262](262.h) |
| [136](136.h) | [242](242.h), [256](256.h) |
| [159](159.h) | [184](184.h), [263](263.h), [271](271.h), [278](278.h) |
| [174](174.h) | [181](181.h), [183](183.h), [185](185.h) |
| [180](180.h) | [182](182.h), [267](267.h), [270](270.h), [277](277.h), [284](284.h), [287](287.h), [290](290.h), [293](293.h), [295](295.h), [298](298.h) |
| [197](197.h) | [244](244.h), [258](258.h) |
| [198](198.h) | [237](237.h), [251](251.h), [272](272.h), [279](279.h), [283](283.h), [286](286.h), [289](289.h), [292](292.h), [296](296.h), [299](299.h) |
| [202](202.h) | [249](249.h), [265](265.h) |
| [205](205.h) | [239](239.h), [253](253.h) |
| [206](206.h) | [238](238.h), [252](252.h) |
| [216](216.h) | [248](248.h), [264](264.h) |
| [219](219.h) | [245](245.h), [260](260.h), [269](269.h), [276](276.h) |
| [223](223.h) | [246](246.h), [261](261.h) |
| [227](227.h) | [240](240.h), [254](254.h), [268](268.h), [275](275.h), [282](282.h), [285](285.h), [288](288.h), [291](291.h), [294](294.h), [297](297.h), [300](300.h) |
| [233](233.h) | [250](250.h), [266](266.h), [274](274.h), [281](281.h) |
