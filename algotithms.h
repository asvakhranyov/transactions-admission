//
// Created by Андрей Вахранёв on 09.12.2026.
//
#pragma once
#include "parser.h"
#include <numeric>
#include <algorithm>
#include <array>
#include <stdexcept>


struct Algorithms {
public:
    static int64_t Knapsack(const Transaction& transaction) {
        auto& inputs = transaction.inputs;
        auto& outputs = transaction.outputs;

        if (inputs.size() < 2 || outputs.size() < 2) {
            return -1;
        }

        int64_t sum_input = 0;
        int64_t min_input = inputs[0];
        for (auto i : inputs) {
            sum_input += i;
            if (i < min_input) {
                min_input = i;
            }
        }
        int64_t sum_output = 0;
        int64_t min_output = outputs[0];
        for (auto i : outputs) {
            sum_output += i;
            if (i < min_output) {
                min_output = i;
            }
        }
        int64_t max_input = sum_input - min_input;
        int64_t max_output = sum_output - min_output;

        if (max_output <= min_input) {
            return -1;
        }

        auto input_sums = GetSum(inputs);
        auto output_sums = GetSum(outputs);

        int64_t ans = -1;
        int64_t next = -1;

        for (int64_t sum = max_output; sum >= min_input; sum--) {
            if (next != -1 && sum <= max_input && IsReach(input_sums, sum)) {
                int64_t diff = next - sum;
                if (ans == -1 || diff < ans) {
                    ans = diff;
                }
            }

            if (sum >= min_output && IsReach(output_sums, sum)) {
                next = sum;
            }
        }

        return ans;
    }

    static int64_t Mitm(const Transaction& transaction) {
        if (transaction.inputs.size() < 2 || transaction.outputs.size() < 2) {
            return -1;
        }

        std::vector<int64_t> values;
        for (auto i : transaction.inputs) {
            values.push_back(-i);
        }
        for (auto i : transaction.outputs) {
            values.push_back(i);
        }

        std::array<std::vector<int64_t>, 16> left, right;
        int mid = values.size() / 2;
        Gen(values, 0, mid, left);
        Gen(values, mid, values.size(), right);

        for (int i = 0; i < 16; i++) {
            std::sort(left[i].begin(), left[i].end());
            std::sort(right[i].begin(), right[i].end());
        }

        int64_t ans = -1;
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                if ((i | j) != 15) {
                    continue;
                }

                int l = 0;
                int r = right[j].size();
                while (l < left[i].size() && r > 0) {
                    int64_t diff = left[i][l] + right[j][r - 1];
                    if (diff <= 0) {
                        l++;
                    } else {
                        if (ans == -1 || diff < ans) {
                            ans = diff;
                        }
                        r--;
                    }
                }
            }
        }
        return ans;
    }

private:
    static void Gen(const std::vector<int64_t>& values,
                            int begin, int end,
                            std::array<std::vector<int64_t>, 16>& variants) {
        uint64_t limit = 1ull << (end - begin);
        for (uint64_t subset = 0; subset < limit; subset++) {
            int64_t sum = 0;
            int mask = 0;
            for (int pos = begin; pos < end; pos++) {
                int bit = values[pos] < 0 ? 1 : 4;
                if (subset & (1ull << (pos - begin))) {
                    sum += values[pos];
                    mask |= bit;
                } else {
                    mask |= bit << 1;
                }
            }
            variants[mask].push_back(sum);
        }
    }

    static bool IsReach(const std::vector<uint64_t>& dp, int64_t sum) {
        return (dp[sum / 64] & (1ull << (sum % 64))) != 0;
    }

    static std::vector<uint64_t> GetSum(const std::vector<int64_t>& values) {
        int64_t total = 0;
        for (auto i : values) {
            total += i;
        }

        std::vector<uint64_t> dp(total / 64 + 1, 0);
        dp[0] = 1;

        int64_t max_sum = 0;
        for (auto i : values) {
            max_sum += i;
            int64_t block_shift = i / 64;
            int bit_shift = i % 64;

            for (int64_t block = max_sum / 64; block >= block_shift; block--) {
                int64_t diff = block - block_shift;
                uint64_t old = dp[diff] << bit_shift;
                if (bit_shift != 0 && diff > 0) {
                    old |= dp[diff - 1] >> (64 - bit_shift);
                }
                dp[block] |= old;
            }
        }
        return dp;
    }
};
