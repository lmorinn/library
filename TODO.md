# TODO

`[x]` は実装済み, `[v]` は実装済みかつ verify 済み.

## Segment Tree (`src/segment-tree/`)
- [v]: Segment Tree, Lazy Segment Tree — `SegmentTree.hpp`, `LazySegmentTree.hpp`
- []: Persistent Array, Segment Tree, Lazy Segment Tree — `PersistentArray.hpp`, `PersistentSegmentTree.hpp`, `PersistentLazySegmentTree.hpp`
- [v]: Disjoint Sparse Table — `DisjointSparseTable.hpp`
- []: Sqrt Tree — `SqrtTree.hpp`
- []: Binary Trie (XOR affaint, max xor, min xor, lower bound, upper bound) — `BinaryTrie.hpp`

## Graph (`src/graph/`)
- [v]: Graph Template — `GraphTemplate.hpp`
- [v]: SCC — `SCC.hpp`
- [v]: Two SAT — `TwoSAT.hpp`

## Tree (`src/tree/`)
- [v]: Lowest Common Ancestor — `LowestCommonAncestor.hpp`
- []: Euler Tour — `EulerTour.hpp`
- [v]: Heavy Light Decomposition — `HeavyLightDecomposition.hpp`
- [v]: CartesianTree — `CartesianTree.hpp`
- []: Auxiliary Tree — `AuxiliaryTree.hpp`
- []: STT (static top tree) — `StaticTopTree.hpp`

- []: Path Sum (Euler Tour + Fenwick Tree or Cumlative Sum) — `PathSum.hpp`
- []: Path Monoid Product (HLD + Segment Tree) — `PathMonoidProduct.hpp`
- []: SubTree Product (Euler Tour + Segment Tree) — `SubtreeProduct.hpp`

- []: frequency-table-of-tree-distance — `FrequencyTableOfTreeDistance.hpp`

## Fenwick Tree (BIT) (`src/fenwick-tree/`)
- [v]: BIT, Range Update, Point Update — `FenwickTree.hpp` (`FenwickTree`, `ExFenwickTree`)

## Math (`src/math/`)
- []: power with no overflow — `SafePow.hpp`
- []: overflow fixer long long fix — `OverflowSafeInteger.hpp`
- [v]: Modint — `ModInt.hpp`
- [v]: Binom Coefficient — `Binom.hpp`
- [v]: Floor Sum — `FloorSum.hpp`
- [v]: Eratosthenes — `Eratosthenes.hpp`
- [v]: Math (Exgcd, pow) — `Math.hpp`
- []: Euler's Totient Function — `EulerPhi.hpp`
- []: prime count — `PrimeCount.hpp`
- [v]: primitive root — `PrimitiveRoot.hpp` (ランダムテストのみ)
- []: XOR Basis — `XorBasis.hpp`
- [v]: Chinese Remainder Theorem — `ChineseRemainderTheorem.hpp` (ランダムテストのみ)
- []: Baby Step Giants Step — `BabyStepGiantStep.hpp`
- []: Matrix (normal) semigroup structure — `Matrix.hpp`
- []: Stern Brocot Tree — `SternBrocotTree.hpp`

## String (`src/string/`)
- [v]: Rolling Hash — `RollingHash.hpp`
- []: Z Algorithm — `ZAlgorithm.hpp`
- []: Manacher's Algorithm — `Manacher.hpp`
- []: Suffix Array — `SuffixArray.hpp`
- []: Aho Corasick — `AhoCorasick.hpp`
- []: Trie — `Trie.hpp`
- []: WildCard Pattern Matching — `WildcardPatternMatching.hpp`
- []: eerTree — `Eertree.hpp`
- [v]: Run Length Encoding — `RunLengthEncoding.hpp` (ランダムテストのみ)

## Monoid, group (`src/monoid/`)
- []: use well monoid -> min count (lazyseg) — `MinCount.hpp`

## Convolution & FPS (`src/convolution/`)
- []: zeta mebius transform — `ZetaMobiusTransform.hpp`
- []: xor convolution (Hadamard transform) — `XorConvolution.hpp`
- []: FPS pow inv exp sqrt — `FormalPowerSeries.hpp`
- []: liner FPS pow — `SparseFPSPow.hpp`
- []: min plus convolution (concave) — `MinPlusConvolution.hpp`
- []: AND convolution (subset) — `AndConvolution.hpp`
- []: OR convolution (superset) — `OrConvolution.hpp`

## Other Data Structures / Algorithms (`src/data-structure/`)
- [v]: AreaOfUnionOfRectangles — `AreaOfUnionOfRectangles.hpp`
- []: Convex Hull Tric (Deque, online) — `ConvexHullTrick.hpp`
- [v]: Treap with prefix sum — `PrefixSumMultiset.hpp` (ランダムテストのみ. モノイド一般化は TODO)
- []: Monotonic Stack — `MonotonicStack.hpp`
- []: Monotone Minima — `MonotoneMinima.hpp`
- []: LiChaoTree — `LiChaoTree.hpp`
- [v]: Compresshelper — `CompressHelper.hpp` (ランダムテストのみ)
- []: Wavelet Matrix (bit vector) — `WaveletMatrix.hpp`, `BitVector.hpp`
- []: Range Mex Query — `RangeMexQuery.hpp`
- [v]: Cumulative Sum (1D) — `CumulativeSum.hpp`
- []: Cumulative Sum (2D) — `CumulativeSum2D.hpp`
- []: Mo's Algorithm — `MoAlgorithm.hpp`
- [v]: Union Find — `UnionFind.hpp`
- [v]: Erasable Priority Queue — `ExtPriorityQueue.hpp` (ランダムテストのみ)

## Binary Search (`src/binary-search/`)
- []: Binary Search max right of monotone function — `BinarySearch.hpp`
- []: Binary Search lower bound, upper bound — `LowerUpperBound.hpp`
- []: Ternary Search — `TernarySearch.hpp`
- []: golden-section-search — `GoldenSectionSearch.hpp`

## Random Generator (`src/random/`)
- []: Random Generator (xor shift) — `RandomGenerator.hpp`
- []: Tree Generator (random, caterpillar, star, complete, path) — `TreeGenerator.hpp`
- []: Graph Generator (random, tree, DAG, bipartite, planar) — `GraphGenerator.hpp`

## Interactive (`src/interactive/`)
- []: interactive judge — `InteractiveJudge.hpp`

## Flow (`src/flow/`)
- []: Dinic — `Dinic.hpp`
- []: Ford Fulkerson — `FordFulkerson.hpp`
- []: mcf graph — `MinCostFlow.hpp`

## Geometry (`src/geometry/`)
- []: Geometry (2D, 3D) — `Geometry2D.hpp`, `Geometry3D.hpp`
- []: Convex Hull (Graham Scan, Monotone Chain) — `ConvexHull.hpp`
- []: Rotating Calipers — `RotatingCalipers.hpp`
- []: Polygon, Circle, Line, Segment, Point — `Polygon.hpp`, `Circle.hpp`, `Line.hpp`, `Segment.hpp`, `Point.hpp`
- []: Geometry Intersection (line-line, line-segment, segment-segment, circle-line, circle-segment, circle-circle) — `Intersection.hpp`

## Techniques (`src/technique/`)
- []: Two Pointers (add, rem, like Mo's algorithm + check(bool)) — `TwoPointers.hpp`
- []: Sliding Window (lambda function) — `SlidingWindow.hpp`
- []: inclusion/exclusion helper — `InclusionExclusion.hpp`
- []: monoid on doubling — `Doubling.hpp`

## Template (`src/template/`)
- [v]: Contest Template — `template.hpp`
