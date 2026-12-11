//
// Created by Андрей Вахранёв on 09.12.2026.
//
#pragma once

#include <cmath>
#include <fstream>
#include <vector>

#include "json.hpp"

using std::int64_t;

struct Transaction {
    std::string transaction_id;
    std::vector<std::string> input_addresses;
    std::vector<std::string> output_addresses;
    std::vector<int64_t> inputs;
    std::vector<int64_t> outputs;
};

using json = nlohmann::json;

class Parser {
    struct RawTrans {
        void Add(int x, std::string a, int64_t b) {
            if (x == 0) {
                outputs.emplace_back(a, b);
            } else {
                inputs.emplace_back(a, b);
            }
        }
        std::vector<std::pair<std::string, int64_t>> inputs;
        std::vector<std::pair<std::string, int64_t>> outputs;
    };

public:
    static std::vector<Transaction> Run(std::ifstream& file) {
        std::string s;
        std::string last_transaction;
        RawTrans last;
        std::vector<Transaction> ans;
        while (std::getline(file, s)) {
            auto data = json::parse(s);
            int is_input = data["is_input"];
            double value_btc = data["value_btc"];
            int64_t cnt = std::llround(value_btc * 100'000'000);
            std::string id = data["txid"];
            std::string address = data["address"];
            if (id == last_transaction) {
                last.Add(is_input, address, cnt);
            } else {
                if (!last_transaction.empty()) {
                    ans.push_back(Get(last, last_transaction));
                }
                last = {};
                last.Add(is_input, address, cnt);
                last_transaction = id;
            }
        }
        if (!last_transaction.empty()) {
            ans.push_back(Get(last, last_transaction));
        }
        return ans;
    }

    static Transaction Get(RawTrans& trans, const std::string& id) {
        std::map<std::string, int64_t> inputs;
        std::map<std::string, int64_t> outputs;
        for (auto& [a, b] : trans.inputs) {
            inputs[a] += b;
        }
        for (auto& [a, b] : trans.outputs) {
            outputs[a] += b;
        }
        Transaction transaction;
        for (auto& [a, b] : inputs) {
            if (outputs.contains(a)) {
                if (outputs[a] < b) {
                    transaction.inputs.emplace_back(b - outputs[a]);
                    transaction.input_addresses.emplace_back(a);
                }
            }
            else {
                transaction.inputs.emplace_back(b);
                transaction.input_addresses.emplace_back(a);
            }
        }
        for (auto& [a, b] : outputs) {
            if (inputs.contains(a)) {
                if (inputs[a] < b) {
                    transaction.outputs.emplace_back(b - inputs[a]);
                    transaction.output_addresses.emplace_back(a);
                }
            }
            else {
                transaction.outputs.emplace_back(b);
                transaction.output_addresses.emplace_back(a);
            }
        }
        transaction.transaction_id = id;
        return transaction;
    }
};
