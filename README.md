# PoolPlay

This is a script selecting the best set of rows for pool games in Svenska Spel.

# Compile

Install dependencies and compile according to below on Linux platform.

## Install dependencies

``` console
sudo apt-get install g++
sudo apt install libboost-all-dev
sudo apt-get install libsfml-dev
```

## Compile

```console
git clone git@github.com:NiclasSvensson/PoolPlay.git
cd PoolPlay
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

# Run

Fill in input according to the upcoming section below and run the application as descibed below. 

```console
cd build
./app
```

## Input

Fill in the `input.txt` file according to below. The text is generated be copying and pasting from the [Svenska Spel](https://spela.svenskaspel.se/stryktipset/) website.

```console
1
Manchester United - Nottingham
Svenska folket
61%
19%
20%
Odds
1,76
3,95
4,90
2
Aston Villa - Southampton
Svenska folket
61%
21%
18%
Odds
1,46
5,10
6,75
3
Brentford - Newcastle
Svenska folket
41%
26%
33%
Odds
2,70
3,75
2,55
4
Crystal Palace - Manchester City
Svenska folket
32%
24%
44%
Odds
5,60
4,35
1,61
5
Cardiff - Watford
Svenska folket
41%
27%
32%
Odds
2,20
3,60
3,25
6
Hull - Blackburn
Svenska folket
37%
26%
37%
Odds
2,70
3,40
2,65
7
Luton - Swansea
Svenska folket
47%
26%
27%
Odds
2,25
3,40
3,35
8
Millwall - Coventry
Svenska folket
50%
27%
23%
Odds
2,60
3,05
3,05
9
Plymouth - Oxford
Svenska folket
47%
26%
27%
Odds
2,55
3,40
2,85
10
Portsmouth - Bristol City
Svenska folket
36%
27%
37%
Odds
3,10
3,25
2,43
11
Queens Park Rangers - Norwich
Svenska folket
36%
27%
37%
Odds
3,05
3,50
2,33
12
Barnsley - Birmingham
Svenska folket
37%
26%
37%
Odds
3,65
3,95
1,92
13
Mansfield - Huddersfield
Svenska folket
36%
28%
36%
Odds
3,35
3,70
2,08
```

## Output

The output is formatted according to below and written to `output.txt`. The file can be directly submitted at Svenska Spels website.

```console
E,1,1,1,2,1,2,1,X,1,2,1,2,2
E,1,1,1,2,1,2,1,2,1,2,1,2,2
E,1,1,1,2,1,1,1,1,1,2,X,2,2
E,1,1,1,2,1,1,1,2,1,1,2,2,2
E,1,1,1,2,1,1,1,X,1,1,2,2,2
E,1,1,1,2,1,1,1,1,2,X,2,2,2
E,1,1,2,2,1,2,1,1,1,2,2,2,1
E,1,1,1,2,1,1,2,1,1,2,2,2,2
E,1,1,1,2,1,2,X,1,1,2,2,2,2
E,1,1,2,2,1,1,1,2,1,X,2,2,2
E,1,1,2,2,1,1,1,X,1,X,2,2,2
E,1,1,1,2,2,1,1,1,1,2,2,2,2
E,1,1,1,2,1,X,1,X,1,2,2,2,2
E,1,1,2,2,1,1,1,X,X,2,2,2,2
E,1,1,2,2,1,1,1,2,X,2,2,2,2
E,1,1,1,2,1,X,1,2,1,2,2,2,2
E,1,1,1,2,1,2,1,1,1,2,X,2,2
E,1,1,1,2,1,2,1,2,1,1,2,2,2
E,1,1,1,2,1,2,1,X,1,1,2,2,2
E,1,1,1,2,1,2,1,1,2,X,2,2,2
E,1,1,1,2,1,1,1,1,2,2,1,2,2
E,1,1,1,2,1,2,2,1,1,2,2,2,2
E,1,1,2,2,1,2,1,X,1,X,2,2,2
E,1,1,2,2,1,2,1,2,1,X,2,2,2
E,1,1,2,2,1,1,1,X,1,2,1,2,2
E,1,1,2,2,1,1,1,2,1,2,1,2,2
E,1,1,1,2,2,2,1,1,1,2,2,2,2
E,1,1,2,2,1,2,1,X,X,2,2,2,2
E,1,1,2,2,1,2,1,2,X,2,2,2,2
E,1,1,1,2,1,2,1,1,2,2,1,2,2
E,1,1,2,2,1,1,X,1,1,2,2,2,2
E,1,1,1,2,1,1,1,1,2,1,2,2,2
E,1,1,2,2,1,2,1,X,1,2,1,2,2
E,1,1,2,2,1,2,1,2,1,2,1,2,2
E,1,1,2,2,1,1,1,1,1,2,X,2,2
E,1,1,2,2,1,1,1,2,1,1,2,2,2
E,1,1,2,2,1,1,1,X,1,1,2,2,2
E,1,1,2,2,1,1,1,1,2,X,2,2,2
E,1,1,1,2,1,X,1,1,2,2,2,2,2
E,1,1,2,2,1,1,2,1,1,2,2,2,2
E,1,1,2,2,1,2,X,1,1,2,2,2,2
E,1,1,1,2,1,2,1,1,2,1,2,2,2
E,1,1,2,2,2,1,1,1,1,2,2,2,2
E,1,1,2,2,1,X,1,X,1,2,2,2,2
E,1,1,2,2,1,X,1,2,1,2,2,2,2
E,1,1,2,2,1,2,1,1,1,2,X,2,2
E,1,1,X,2,1,1,1,1,1,2,2,2,2
E,1,1,2,2,1,2,1,2,1,1,2,2,2
E,1,1,2,2,1,2,1,X,1,1,2,2,2
E,1,1,2,2,1,2,1,1,2,X,2,2,2
E,1,1,2,2,1,1,1,1,2,2,1,2,2
E,1,1,2,2,1,2,2,1,1,2,2,2,2
E,1,1,2,2,2,2,1,1,1,2,2,2,2
E,1,1,X,2,1,2,1,1,1,2,2,2,2
E,1,1,2,2,1,2,1,1,2,2,1,2,2
E,1,1,2,2,1,1,1,1,2,1,2,2,2
E,1,1,1,2,1,1,1,1,1,X,2,2,2
E,1,1,1,2,1,1,1,1,X,2,2,2,2
E,1,1,2,2,1,X,1,1,2,2,2,2,2
E,1,1,2,2,1,2,1,1,2,1,2,2,2
E,1,1,1,2,1,2,1,1,1,X,2,2,2
E,1,1,1,2,1,1,1,2,2,2,2,2,2
E,1,1,1,2,1,1,1,X,2,2,2,2,2
E,1,1,1,2,1,1,1,1,1,2,1,2,2
E,1,1,1,2,1,2,1,1,X,2,2,2,2
E,1,1,1,2,1,2,1,X,2,2,2,2,2
E,1,1,1,2,1,2,1,2,2,2,2,2,2
E,1,1,1,2,1,2,1,1,1,2,1,2,2
E,1,1,1,2,1,1,1,1,1,1,2,2,2
E,1,1,2,2,1,1,1,1,1,X,2,2,2
E,1,1,1,2,1,X,1,1,1,2,2,2,2
E,1,1,2,2,1,1,1,1,X,2,2,2,2
E,1,1,1,2,1,2,1,1,1,1,2,2,2
E,1,1,2,2,1,2,1,1,1,X,2,2,2
E,1,1,2,2,1,1,1,2,2,2,2,2,2
E,1,1,2,2,1,1,1,X,2,2,2,2,2
E,1,1,2,2,1,1,1,1,1,2,1,2,2
E,1,1,2,2,1,2,1,1,X,2,2,2,2
E,1,1,2,2,1,2,1,2,2,2,2,2,2
E,1,1,2,2,1,2,1,X,2,2,2,2,2
E,1,1,2,2,1,2,1,1,1,2,1,2,2
E,1,1,2,2,1,1,1,1,1,1,2,2,2
E,1,1,2,2,1,X,1,1,1,2,2,2,2
E,1,1,2,2,1,2,1,1,1,1,2,2,2
E,1,1,1,2,1,1,1,2,1,2,2,2,2
E,1,1,1,2,1,1,1,X,1,2,2,2,2
E,1,1,1,2,1,2,1,X,1,2,2,2,2
E,1,1,1,2,1,2,1,2,1,2,2,2,2
E,1,1,1,2,1,1,1,1,2,2,2,2,2
E,1,1,2,2,1,1,1,X,1,2,2,2,2
E,1,1,2,2,1,1,1,2,1,2,2,2,2
E,1,1,1,2,1,2,1,1,2,2,2,2,2
E,1,1,2,2,1,2,1,2,1,2,2,2,2
E,1,1,2,2,1,2,1,X,1,2,2,2,2
E,1,1,2,2,1,1,1,1,2,2,2,2,2
E,1,1,2,2,1,2,1,1,2,2,2,2,2
E,1,1,1,2,1,1,1,1,1,2,2,2,2
E,1,1,1,2,1,2,1,1,1,2,2,2,2
E,1,1,2,2,1,1,1,1,1,2,2,2,2
E,1,1,2,2,1,2,1,1,1,2,2,2,2
```