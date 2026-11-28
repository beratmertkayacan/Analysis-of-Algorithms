# Plagiarism Detector — CMP3005 Term Project

A C++17 command-line tool that finds which sentences of a main document were copied, either word for word or with small edits, from a folder of source documents. It reports each source document's **similarity percentage**, ranks the documents, and prints the copied sentence pairs.

The project ships **two detectors that give identical results**:

| Detector | Idea | Sample set (20 docs, 2,012 sentences) |
|---|---|---|
| **Brute force** | Compare every main sentence with every document sentence | ~315 ms |
| **Efficient** (default) | Build an inverted index with our own hash table, then compare only *candidate* sentences | ~9 ms |

---

## Table of contents

1. [Quick start](#quick-start)
2. [Input and output](#input-and-output)
3. [Repository structure](#repository-structure)
4. [Pipeline overview](#pipeline-overview)
5. [Text processing](#text-processing)
6. [Similarity rule](#similarity-rule)
7. [Brute force detector](#brute-force-detector)
8. [Efficient detector](#efficient-detector)
9. [Hash table](#hash-table)
10. [Complexity summary](#complexity-summary)
11. [Empirical results](#empirical-results)
12. [Correctness checks](#correctness-checks)
13. [Design decisions](#design-decisions)
14. [Limitations](#limitations)
15. [Requirements checklist](#requirements-checklist)
16. [Team](#team)

---

## Quick start

**Requirements:** a C++17 compiler (g++ ≥ 8 or clang ≥ 7). No external libraries are used.

```bash
# 1) Build (from the repository root)
mkdir -p build
g++ -std=c++17 -O2 -Wall src/*.cpp -o build/plagiarism_detector

# 2) Run on the sample set. The program reads main_doc.txt and documents/
cd data/sample_set
../../build/plagiarism_detector              # efficient detector (default)
../../build/plagiarism_detector brute        # brute force detector
../../build/plagiarism_detector benchmark    # timing table for both detectors
```

To run on another test set (for example the hidden set), `cd` into the folder that contains `main_doc.txt` and `documents/` and run the same binary. File names are never hard-coded.

| Mode | What it does |
|---|---|
| `efficient` (default) | Runs the indexed detector and prints the ranked results |
| `brute` | Runs the brute force detector and prints the ranked results |
| `benchmark` | Runs both detectors on growing inputs, prints average times, the speed-up and whether the two results are identical |

An unknown mode prints a usage message and exits with code `1`.

---

## Input and output

**Input** (read from the current working directory):

```
main_doc.txt          the document under suspicion
documents/            source documents: document1.txt ... documentN.txt
```

**Output:** documents sorted by similarity (highest first). For each document the program shows up to 5 matched sentence pairs, sorted by match score. Below each main sentence it prints the matching sentence from the source document:

```
1) document18.txt   similarity 26.7%   (8 of 30 sentences)
   "The power of Congress over this subject should not be surrendered until ..."
   "The power of Congress over this subject should not be surrendered until ..."
   ...
   ... and 3 more pairs
2) document14.txt   similarity 16.7%   (5 of 30 sentences)
   ...
20) document19.txt   similarity 0.0%   (0 of 30 sentences)

Mode: efficient   detection time: 9.021 ms
```

**Similarity percentage** of a document = (number of main sentences matched in that document) / (total number of main sentences) × 100.

The reported time covers **only the detection step**. File reading and sentence splitting are the same for both detectors, so they are left out to keep the comparison fair.

---

## Repository structure

```
.
├── README.md
├── .gitignore
├── data/
│   └── sample_set/
│       ├── main_doc.txt            30 sentences; 20 are copied from 5 documents
│       ├── documents/              20 source documents (~76k words, 2,012 sentences)
│       └── expected_output.txt     ground truth, including which edit was made to each copy
└── src/
    ├── main.cpp                    entry point: parses the mode and runs the pipeline
    ├── document_loader.{h,cpp}     finds and reads the .txt files, sorted by the number in the file name
    ├── text_processing.{h,cpp}     sentence splitting and word normalisation
    ├── similarity.{h,cpp}          word-level edit distance and the match threshold
    ├── detection_result.h          result structs shared by both detectors
    ├── brute_force.{h,cpp}         brute force detector
    ├── hashing.{h,cpp}             our hash function and separate-chaining hash table
    ├── efficient_detector.{h,cpp}  inverted index + candidate filtering detector
    ├── output_printer.{h,cpp}      ranking and formatted output
    └── benchmark.{h,cpp}           empirical timing experiment
```

Each module has one job and exposes it through its header. Both detectors return the same `vector<DetectionResult>`, so `output_printer` and `benchmark` work with either one without knowing which detector ran.

---

## Pipeline overview

```mermaid
flowchart LR
    A[main_doc.txt<br/>documents/*.txt] --> B[document_loader<br/>read files]
    B --> C[text_processing<br/>split sentences<br/>normalise words]
    C --> D{mode}
    D -- brute --> E[brute_force<br/>all pairs]
    D -- efficient --> F[efficient_detector<br/>hash index + candidates]
    D -- benchmark --> G[benchmark<br/>both, timed]
    E --> H[similarity<br/>edit distance ≥ 0.80]
    F --> H
    H --> I[output_printer<br/>rank + print]
```

---

## Text processing

Implemented in [src/text_processing.cpp](src/text_processing.cpp).

**Sentence splitting.** A sentence ends at `.`, `?` or `!` when the next character is whitespace, with these exceptions:

| Rule | Example | Why |
|---|---|---|
| A closing quote stays with its sentence | `...he said."` | Keeps the original text intact for the output |
| No split when there is no space after the dot | `1.5`, `U.S.A` | Numbers and dotted forms are not sentence ends |
| Common abbreviations do not split | `Mr.`, `Mrs.`, `Dr.`, `St.` | These appear often in the source texts |
| Single-letter initials do not split | `John S. Smith` | Initials are not sentence ends (but `1960's.` is) |
| A blank line ends a sentence | titles, headings | Headings often have no final punctuation |
| Whitespace runs become one space | line breaks inside a sentence | The original sentence prints as one clean line |

**Word normalisation.** Each sentence is also stored as a list of words that are lower-case and contain only letters and digits. Punctuation splits words: `well-nigh` becomes `well`, `nigh`. This way case and punctuation differences never hide a copy. The original text is kept separately for printing.

---

## Similarity rule

Implemented in [src/similarity.cpp](src/similarity.cpp).

Two sentences are compared **word by word** with a dynamic-programming edit distance, the (m+1)×(n+1) table method. The allowed operations, each costing 1, are:

- insert a word
- delete a word
- replace a word
- swap two adjacent words (for example `careful attention` → `attention careful`)

This is the *optimal string alignment* version of the Damerau–Levenshtein distance, applied to words instead of characters. The score is

```
score(a, b) = 1 − distance(a, b) / max(|a|, |b|)
```

Two sentences **match when score ≥ 0.80** (`MATCH_THRESHOLD` in [src/similarity.h](src/similarity.h)). For each document, every main sentence is matched to **at most one** sentence, the one with the highest score.

**Why 0.80?** In the sample set:

- The shortest copied sentence has 13 words. Even with two edits its score is 1 − 2/13 ≈ 0.85, which is above the threshold.
- Edited copies score **at least 0.857**.
- Unrelated sentences score **at most about 0.2**.

The threshold sits in a wide gap between the two groups, so small changes in sentence length or the number of edits do not flip the decision.

---

## Brute force detector

Implemented in [src/brute_force.cpp](src/brute_force.cpp).

```
for each document D:
    for each main sentence i:
        best ← the sentence j of D with the highest score(i, j)   (first one on ties)
        if score(i, best) ≥ 0.80: record match (i, best)
    similarity(D) ← matches / |main sentences| × 100
```

Simple and obviously correct. It is the **reference** that the efficient detector is checked against.

---

## Efficient detector

Implemented in [src/efficient_detector.cpp](src/efficient_detector.cpp). It uses a **space-for-time trade-off**: spend extra memory on an index once, then skip almost all of the expensive edit-distance computations.

**Step 1: build an inverted index.** For every word in every document, the hash table stores the list of sentences that contain it (`word → [(doc, sentence), ...]`). Each sentence is stored at most once per word.

**Step 2: find candidates.** For each main sentence:

1. Take its **distinct** words.
2. For each word, walk the word's sentence list in the index and add 1 to a `shared[doc][sentence]` counter.
3. A document sentence is a **candidate** only if it shares at least **half** of the main sentence's distinct words.

**Step 3: verify.** Compute the full edit-distance score **only for the candidates**. Then apply exactly the same "best sentence per document, score ≥ 0.80, earliest on ties" rule as brute force.

The counters are reset using the list of sentences that were touched, not by clearing the whole array. This keeps the cost of each main sentence proportional to the work actually done.

**Why the filter does not lose real copies.** Let the main sentence have m words. If score ≥ 0.80, then distance ≤ 0.2·max(m, n). The length difference alone costs edits, so n ≤ 1.25m and therefore distance ≤ 0.25m. A word that is completely missing from the document sentence costs at least one edit, so **at most 0.25m distinct words can be missing**. So any sentence in which at least half of the words are distinct (true for natural-language sentences) passes the 50% filter. The filter removes unrelated sentences, which share only a few common words, and keeps every true copy. The benchmark confirms this: the results are identical at every input size.

---

## Hash table

Implemented in [src/hashing.cpp](src/hashing.cpp). The hash function and the hash table are written from scratch. No `std::unordered_map` is used.

| Part | Choice |
|---|---|
| Hash function | Polynomial rolling hash `h = h·31 + c` over the word's characters (unsigned 64-bit, wraps mod 2⁶⁴) |
| Index | `h(K) = hashWord(K) mod m` |
| Table size m | the smallest prime ≥ total words / 10 (`nextPrime`) |
| Collision handling | **Open hashing (separate chaining)**: each cell is a `std::list` of entries |
| Entry | the word (key) + a `vector` of sentence references (value) |

A prime table size spreads the hash values evenly over the cells. Dividing the total word count by 10 is a good estimate of the number of *distinct* words. On the sample set this gives **m = 7,589 cells for n = 6,788 distinct words, load factor α ≈ 0.89**. The chains stay short (average successful search ≈ 1 + α/2 comparisons) without wasting memory.

---

## Complexity summary

Notation: **M** = main sentences, **N** = total document sentences, **D** = documents, **L** = words per sentence, **W** = total words in the documents (≈ N·L), **P** = total length of the index lists visited, **C** = total number of candidates verified.

| | Time | Extra space |
|---|---|---|
| Edit distance of one pair | Θ(L²) | Θ(L²) DP table |
| **Brute force** | **Θ(M · N · L²)** | Θ(L²) |
| Index construction | Θ(W · (1 + α)) average | Θ(W) |
| Candidate search | O(M · (L log L + P + D)) | Θ(N) counters |
| Verification | O(C · L²) | Θ(L²) |
| **Efficient, total** | **O(W + M·(L log L + P + D) + C·L²)** average | Θ(W + N) |
| **Efficient, worst case** | O(M · N · L²): every sentence becomes a candidate | Θ(W + N) |

In practice C ≪ M·N: each main sentence keeps only a handful of candidates. So the dominant L² term runs a few dozen times instead of M·N ≈ 60,000 times on the sample set. Typical running time is close to linear in the input size.

---

## Empirical results

Output of `benchmark` on the sample set (Apple clang 17, `-O2`, average of 5 runs). Sizes above 20 documents reuse the same documents to make the input larger.

| Documents | Sentences | Brute force (ms) | Efficient (ms) | Speed-up | Same result |
|---:|---:|---:|---:|---:|:---:|
| 4 | 403 | 64.51 | 1.32 | 48.9× | yes |
| 8 | 805 | 126.31 | 2.18 | 58.0× | yes |
| 12 | 1,207 | 185.38 | 2.91 | 63.8× | yes |
| 16 | 1,610 | 247.32 | 3.59 | 68.8× | yes |
| 20 | 2,012 | 325.99 | 4.55 | 71.6× | yes |
| 40 | 4,024 | 633.24 | 8.13 | 77.9× | yes |
| 80 | 8,048 | 1286.95 | 12.50 | 102.9× | yes |

**Observations**

- Brute force grows **linearly in N**, as Θ(M·N·L²) predicts: 20× more sentences (403 → 8,048) take 20× more time (64.5 → 1,287 ms).
- The efficient detector grows much more slowly: 20× more sentences take about 9.5× more time. Most of its work is cheap index lookups, and the costly L² verification runs on only a few candidates.
- The speed-up **increases with input size** (49× → 103×). This is the expected behaviour of a space-for-time trade-off: the fixed cost of building the index is spread over more work.

Absolute times depend on the machine. The ratios and trends are what matter.

---

## Correctness checks

1. **Ground truth:** [data/sample_set/expected_output.txt](data/sample_set/expected_output.txt) lists the 20 copied sentences and the edit made to each one: word replaced, deleted, inserted or swapped. Both detectors find all 20, with the same similarity percentages and ranking (26.7%, 16.7%, 13.3%, 6.7%, 3.3%, then 0.0% for all others).
2. **Cross-check:** the `benchmark` mode compares the brute force and efficient results pair by pair at every input size (`same_result` column).
3. **Clean build:** the project compiles with `-Wall` without warnings.

---

## Design decisions

| Decision                                | Alternatives considered                            | Why we chose it                                                                                                                                                            |
| --------------------------------------- | -------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Sentence-level** comparison           | n-gram / shingle overlap over the whole text       | The task asks for copied *sentences* and which pairs match. Comparing sentences gives that result directly.                                                                |
| **Word-level** edit distance            | Character-level Levenshtein, Jaccard similarity    | The edits in the task are word edits. Word-level DP is ~5× shorter than character-level on each side (~25× fewer cells), and unlike Jaccard it is sensitive to word order. |
| Counting **adjacent swaps as one edit** | Plain Levenshtein (a swap = 2 edits)               | The sample set contains swapped word pairs. Counting each as one edit keeps edited copies well above the threshold.                                                        |
| **Fixed threshold 0.80**                | Top-k scores, a per-document threshold             | There is a clear gap between copies (≥ 0.857) and unrelated sentences (≤ ~0.2). A fixed threshold is simple to explain and stable.                                         |
| **Inverted index + candidate filter**   | Hashing whole sentences, rolling-hash fingerprints | Hashing a whole sentence finds only exact copies. A word index also finds edited copies, and the exact edit-distance check keeps the result identical to brute force.      |
| **Own hash table, separate chaining**   | `std::unordered_map`, open addressing              | Shows the hashing method from the course, is easy to reason about with α ≈ 1, and needs no deletion handling.                                                              |
| **Prime table size ≈ W/10**             | Power-of-two size                                  | A prime modulus spreads the polynomial hash values better. W/10 is a good estimate of the number of distinct words, so α stays close to 1.                                 |
| **Shared** `DetectionResult` **struct** | Each detector prints its own output                | Output and benchmark code are written once, and the two detectors can be compared directly.                                                                                |
| **Timing only the detection step**      | Timing the whole program                           | Reading and splitting files are the same for both detectors. Leaving them out keeps the comparison fair.                                                                   |
| **Natural sort of file names**          | Plain alphabetical order                           | `document2` comes before `document10`, so the output order is predictable.                                                                                                 |

---

## Limitations

- **Paraphrasing is not detected:** reordered clauses, synonyms throughout a sentence, or a sentence split in two fall below the threshold by design.
- **Sentence splitting is rule-based:** an unusual abbreviation that is not in the list can split a sentence in two.
- **English, ASCII text is assumed:** non-ASCII letters are treated as separators during normalisation.
- **Worst-case input:** if every sentence used the same few words, every sentence would become a candidate, and the efficient detector would fall back to brute-force complexity.
- **One file at a time:** each document is read into memory whole. This is fine for the project's input sizes.

---

## Requirements checklist

| Requirement | Where |
|---|---|
| Read `main_doc.txt` and a folder of documents without hard-coded names | [src/document_loader.cpp](src/document_loader.cpp) |
| Similarity % per document, sorted, top-5 sentence pairs | [src/output_printer.cpp](src/output_printer.cpp) |
| Brute force solution | [src/brute_force.cpp](src/brute_force.cpp) |
| Efficient solution with own hashing | [src/efficient_detector.cpp](src/efficient_detector.cpp), [src/hashing.cpp](src/hashing.cpp) |
| Brute force and efficient give identical output | `benchmark` mode, `same_result` column |
| Detection time printed | end of every run |
| Empirical running-time comparison | [src/benchmark.cpp](src/benchmark.cpp), [Empirical results](#empirical-results) |
| C++17 with only the standard library | whole `src/` |

---

## Team

| Member                  | GitHub                                                   |
| ----------------------- | -------------------------------------------------------- |
| Berat Mert Kayacan      | [@beratmertkayacan](https://github.com/beratmertkayacan) |
| _Mehmet Yiğit Eyüboğlu_ | [@mehmeteyuboglu](https://github.com/mehmeteyuboglu)     |
| _Demir Nedim Altunay_   | [@demirne13](https://github.com/demirne13)               |
