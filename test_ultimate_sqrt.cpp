#include "ultimate_sqrt.hpp"
#include <gtest/gtest.h>

#include <vector>
#include <list>
#include <forward_list>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <cmath>

namespace {
    constexpr double proverka = 1e-9;
}

//Scalar

TEST(UltimateSqrtTest, ScalarDouble) {
    EXPECT_NEAR(ultimate_sqrt(4.0), 2.0, proverka);
    EXPECT_NEAR(ultimate_sqrt(9.0), 3.0, proverka);
    EXPECT_NEAR(ultimate_sqrt(2.25), 1.5, proverka);
}

TEST(UltimateSqrtTest, ScalarFloat) {
    EXPECT_NEAR(ultimate_sqrt(4.0f), 2.0f, static_cast<float>(proverka));
    EXPECT_NEAR(ultimate_sqrt(16.0f), 4.0f, static_cast<float>(proverka));
}

TEST(UltimateSqrtTest, ScalarInt) {
    EXPECT_NEAR(ultimate_sqrt(16), 4.0, proverka);
    EXPECT_NEAR(ultimate_sqrt(25), 5.0, proverka);
}

TEST(UltimateSqrtTest, ScalarLong) {
    EXPECT_NEAR(ultimate_sqrt(64L), 8.0, proverka);
}

TEST(UltimateSqrtTest, ScalarUnsignedInt) {
    EXPECT_NEAR(ultimate_sqrt(81U), 9.0, proverka);
}

TEST(UltimateSqrtTest, NegativeValue) {
    double result = ultimate_sqrt(-4.0);
    EXPECT_TRUE(std::isnan(result));
}

//vector

TEST(UltimateSqrtTest, Vector) {
    std::vector<double> input = {4.0, 9.0, 16.0};
    auto result = ultimate_sqrt(input);
    ASSERT_EQ(result.size(), 3);
    EXPECT_NEAR(result[0], 2.0, proverka);
    EXPECT_NEAR(result[1], 3.0, proverka);
    EXPECT_NEAR(result[2], 4.0, proverka);
}

TEST(UltimateSqrtTest, NegativeVector) {
    std::vector<double> input = {4.0, -9.0, 16.0};
    auto result = ultimate_sqrt(input);
    ASSERT_EQ(result.size(), 3);
    EXPECT_NEAR(result[0], 2.0, proverka);
    EXPECT_TRUE(std::isnan(result[1]));
    EXPECT_NEAR(result[2], 4.0, proverka);
}

//list

TEST(UltimateSqrtTest, List) {
    std::list<double> input = {1.0, 25.0, 0.0};
    auto result = ultimate_sqrt(input);
    auto it = result.begin();
    EXPECT_NEAR(*it++, 1.0, proverka);
    EXPECT_NEAR(*it++, 5.0, proverka);
    EXPECT_NEAR(*it++, 0.0, proverka);
    EXPECT_EQ(it, result.end());
}

//forward_list

TEST(UltimateSqrtTest, ForwardList) {
    std::forward_list<double> input = {36.0, 49.0};
    auto result = ultimate_sqrt(input);
    auto it = result.begin();
    EXPECT_NEAR(*it++, 6.0, proverka);
    EXPECT_NEAR(*it++, 7.0, proverka);
    EXPECT_EQ(it, result.end());
}

//map

TEST(UltimateSqrtTest, Map) {
    std::map<std::string, double> input = {{"a", 64.0}, {"b", 81.0}};
    auto result = ultimate_sqrt(input);
    EXPECT_NEAR(result.at("a"), 8.0, proverka);
    EXPECT_NEAR(result.at("b"), 9.0, proverka);
    EXPECT_EQ(result.size(), 2);
}

//unordered_map

TEST(UltimateSqrtTest, UnorderedMap) {
    std::unordered_map<int, double> input = {{1, 100.0}, {2, 121.0}};
    auto result = ultimate_sqrt(input);
    EXPECT_NEAR(result.at(1), 10.0, proverka);
    EXPECT_NEAR(result.at(2), 11.0, proverka);
    EXPECT_EQ(result.size(), 2);
}

//set

TEST(UltimateSqrtTest, Set) {
    std::set<double> input = {4.0, 16.0, 25.0};
    auto result = ultimate_sqrt(input);
    EXPECT_EQ(result, (std::set<double>{2.0, 4.0, 5.0}));
}

//unordered_set

TEST(UltimateSqrtTest, UnorderedSet) {
    std::unordered_set<double> input = {9.0, 36.0, 49.0};
    auto result = ultimate_sqrt(input);
    EXPECT_EQ(result.size(), 3);
    EXPECT_TRUE(result.contains(3.0));
    EXPECT_TRUE(result.contains(6.0));
    EXPECT_TRUE(result.contains(7.0));
}

//empty containers

TEST(UltimateSqrtTest, EmptyContainers) {
    EXPECT_TRUE(ultimate_sqrt(std::vector<double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::list<double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::forward_list<double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::map<int, double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::unordered_map<int, double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::set<double>{}).empty());
    EXPECT_TRUE(ultimate_sqrt(std::unordered_set<double>{}).empty());
}

//edge cases

TEST(UltimateSqrtTest, EdgeCases) {
    EXPECT_NEAR(ultimate_sqrt(0.0), 0.0, proverka);
    EXPECT_NEAR(ultimate_sqrt(1e-10), 1e-5, 1e-12);
}

//main

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}