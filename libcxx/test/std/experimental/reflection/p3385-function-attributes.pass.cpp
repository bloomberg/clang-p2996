//===----------------------------------------------------------------------===//
//
// Copyright 2024 Bloomberg Finance L.P.
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03 || c++11 || c++14 || c++17 || c++20
// ADDITIONAL_COMPILE_FLAGS: -freflection
// ADDITIONAL_COMPILE_FLAGS: -freflection-latest
// ADDITIONAL_COMPILE_FLAGS: -fattribute-reflection

// <experimental/reflection>
//
// [reflection]

#include <experimental/meta>

[[nodiscard]] int func();

consteval bool testAttributesOfFunc() {
  static_assert(attributes_of(^^func).size() == 1);
  static_assert(attribute_token_of(attributes_of(^^func)[0]) == "nodiscard");
  static_assert(attributes_of(^^func)[0] == ^^[[nodiscard]]);
  return true;
}

using namespace std::meta;

// Test membership independently of collection order.
consteval bool containsAttribute(info entity, info attr) {
  for (auto a : attributes_of(entity)) {
    if (a == attr)
      return true;
  }
  return false;
}

// Distinct arguments across redeclarations.
[[nodiscard("A")]] int differentArguments();
[[nodiscard("B")]] int differentArguments();

consteval bool testDifferentArguments() {
  static_assert(^^[[nodiscard("A")]] != ^^[[nodiscard("B")]]);
  static_assert(attributes_of(^^differentArguments).size() == 2);
  static_assert(containsAttribute(^^differentArguments, ^^[[nodiscard("A")]]));
  static_assert(containsAttribute(^^differentArguments, ^^[[nodiscard("B")]]));
  static_assert(has_attribute(^^differentArguments, ^^[[nodiscard("A")]]));
  static_assert(has_attribute(^^differentArguments, ^^[[nodiscard("B")]]));
  static_assert(!has_attribute(^^differentArguments, ^^[[nodiscard("C")]]));
  static_assert(!has_attribute(^^differentArguments, ^^[[nodiscard]]));
  static_assert(has_attribute(^^differentArguments, ^^[[nodiscard]],
                              attribute_comparison::ignore_argument));
  return true;
}

// Identical attributes must be deduplicated.
[[nodiscard("A")]] int identicalArguments();
[[nodiscard("A")]] int identicalArguments();

consteval bool testIdenticalArguments() {
  static_assert(attributes_of(^^identicalArguments).size() == 1);
  static_assert(containsAttribute(^^identicalArguments, ^^[[nodiscard("A")]]));
  return true;
}

// Mixed identical and distinct attributes.
[[nodiscard("A")]] int mixedArguments();
[[nodiscard("B")]] int mixedArguments();
[[nodiscard("A")]] int mixedArguments();

consteval bool testMixedArguments() {
  static_assert(attributes_of(^^mixedArguments).size() == 2);
  static_assert(containsAttribute(^^mixedArguments, ^^[[nodiscard("A")]]));
  static_assert(containsAttribute(^^mixedArguments, ^^[[nodiscard("B")]]));
  return true;
}

// An absent argument is distinct from a non-empty argument.
[[nodiscard]] int optionalArgument();
[[nodiscard("A")]] int optionalArgument();

consteval bool testOptionalArgument() {
  static_assert(attributes_of(^^optionalArgument).size() == 2);
  static_assert(containsAttribute(^^optionalArgument, ^^[[nodiscard]]));
  static_assert(containsAttribute(^^optionalArgument, ^^[[nodiscard("A")]]));
  return true;
}

// Distinct attribute-tokens mapping to the same semantic attribute kind.
[[nodiscard]] int differentSpellings();
[[clang::warn_unused_result]] int differentSpellings();
[[gnu::warn_unused_result]] int differentSpellings();

consteval bool testDifferentSpellings() {
  static_assert(attributes_of(^^differentSpellings).size() == 3);
  static_assert(has_attribute(^^differentSpellings, ^^[[nodiscard]]));
  static_assert(has_attribute(^^differentSpellings,
                              ^^[[clang::warn_unused_result]]));
  static_assert(has_attribute(^^differentSpellings,
                              ^^[[gnu::warn_unused_result]]));
  return true;
}

int main()
{
    static_assert(testAttributesOfFunc());
    static_assert(testDifferentArguments());
    static_assert(testIdenticalArguments());
    static_assert(testMixedArguments());
    static_assert(testOptionalArgument());
    static_assert(testDifferentSpellings());
}
