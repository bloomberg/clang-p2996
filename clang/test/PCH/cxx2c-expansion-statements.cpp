// RUN: %clang_cc1 -std=c++26 -fexpansion-statements -emit-pch -o %t %s
// RUN: %clang_cc1 -std=c++26 -fexpansion-statements -include-pch %t -fsyntax-only -verify %s

// `template for` of unknown size should survive a PCH round trip
// previously recorded a garbage expansion count which caused an
// assertion failure or unbounded memory use

// expected-no-diagnostics

#ifndef HEADER
#define HEADER

template <int... Is>
consteval int pack() {
  int n = 0;
  template for (constexpr int i : {Is...})
    n += i;
  return n;
}

template <int N>
struct Array {
  int data[N];
  constexpr const int *begin() const { return data; }
  constexpr const int *end() const { return data + N; }
};

template <int N>
inline constexpr Array<N> array = {{1, 2, 3}};

template <int N>
consteval int iterable() {
  int n = 0;
  template for (constexpr int i : array<N>)
    n += i;
  return n;
}

#else

static_assert(pack<1, 2, 3>() == 6);
static_assert(iterable<3>() == 6);

#endif
