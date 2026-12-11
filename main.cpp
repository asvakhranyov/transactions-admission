#include <fstream>
#include <iostream>
#include <chrono>
#include "parser.h"
#include "algotithms.h"

int main(int argc, const char** argv) {
    std::ifstream file(argv[1]);
    const auto transactions = Parser::Run(file);
    const auto start = std::chrono::steady_clock::now();
    int cnt = 0;
    for (const auto& i : transactions) {
        if (i.inputs.size() + i.outputs.size() < 50) {
            Algorithms::Mitm(i);
        } else {
            Algorithms::Knapsack(i);
            cnt++;
        }
    }
    std::cout << cnt << " / " << transactions.size() << '\n';
    const auto end = std::chrono::steady_clock::now();
    const std::chrono::duration<double> elapsed = end - start;

    std::cout << "Прошло времени: " << elapsed.count() << " с\n";
    return 0;
}
