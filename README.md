# CMP3005 Term Project: Plagiarism Detector

Finds which sentences of `main_doc.txt` were copied (exactly or with small edits)
from the documents in `documents/`, and ranks the documents by similarity.

## Files it reads

- `main_doc.txt`: the document to check
- `documents/document1.txt`, `documents/document2.txt`, ...: the documents to compare against

Both are opened with relative paths, so **run the program from the project root**
(the folder that contains `main_doc.txt` and `documents/`). It takes no user input.

## Build

Requires a C++17 compiler (tested with MSYS2 g++ 13.1.0 on Windows).

```bash
g++ -std=c++17 -Wall -O2 -static src/main.cpp -o main.exe
```

`-std=c++17` is needed for `<filesystem>`. `-static` bundles the C++ runtime into
the executable so it runs from any terminal without DLL errors(encountered in git bash).

## Run

```bash
./main.exe                # efficient version (default)
./main.exe --bruteforce   # brute-force version
```

(In PowerShell use `.\main.exe`.)

Output: one block per document, most similar first, with up to 5 of the most
similar sentence pairs:

```
1) document18.txt   similarity 26.7%
   "<sentence in main_doc.txt>"
   "<matching sentence in document18.txt>"
   ...
```

## Benchmark

```bash
g++ -std=c++17 -Wall -O2 -static src/task3/benchmark.cpp -o benchmark.exe
./benchmark.exe
```

Builds synthetic document sets of 20 to 200 documents (copies of the sample
documents), times both versions and checks that they find the same matches.

## Current results

Sample set (30 sentences in `main_doc.txt`, 20 documents):

| Rank | Document | Similarity |
|---|---|---|
| 1 | document18.txt | 26.7% |
| 2 | document14.txt | 16.7% |
| 3 | document20.txt | 13.3% |
| 4 | document3.txt | 6.7% |
| 5 | document4.txt | 3.3% |

All other documents: 0.0%. Brute force and efficient give identical output.

Running time (median of 3 runs, Windows, g++ -O2):

| Documents | Brute force (ms) | Efficient (ms) | Speedup | Same results |
|---|---|---|---|---|
| 20 | 286.4 | 34.7 | 8.3× | YES |
| 50 | 719.4 | 86.2 | 8.3× | YES |
| 100 | 1409.6 | 174.2 | 8.1× | YES |
| 150 | 2139.1 | 258.1 | 8.3× | YES |
| 200 | 2837.3 | 354.3 | 8.0× | YES |
