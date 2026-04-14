#include "analyze.hpp"

#include <set>
#include <algorithm>
#include <iostream>

#include "help.hpp"

namespace al {

void LoopAnalyzer::analyzeLoops() {
    size_t n = nodeInfos.size();
    std::vector<size_t> number(n, help::kMaxSizeT);
    std::vector<size_t> last(n);
    size_t current = 0;

    std::vector<std::vector<size_t>> backPreds(n);
    std::vector<std::vector<size_t>> nonBackPreds(n);

    dfs(startIdx, current, number, last);

    for (size_t w = 0; w < n; w++) {
        for (size_t v = 0; v < n; v++) {
            for (size_t to : graph[v]) {
                if (number[v] != help::kMaxSizeT && number[w] != help::kMaxSizeT && to == w) {
                    if (isAncestor(number[w], number[v], last)) {
                        backPreds[w].push_back(v);
                    } else {
                        nonBackPreds[w].push_back(v);
                    }
                }
            }
        }
    }

    std::vector<size_t> preorder(n);
    for (size_t i = 0; i < n; i++) {
        if (number[i] != help::kMaxSizeT) {
            preorder[number[i]] = i;
        }
    }

    DSU dsu(n);

    for (size_t wi = n; wi-- > 0; ) {
        size_t w = preorder[wi];
        if (backPreds[w].empty()) {
            continue;
        }

        std::set<size_t> P;

        for (size_t v : backPreds[w]) {
            if (v != w) {
                P.insert(dsu.find(v));
            } else {
                nodeInfos[w].type = kSelf;
            }
        }

        if (P.empty()) {
            continue;
        }

        nodeInfos[w].type = kReducible;
        std::vector<size_t> worklist(P.begin(), P.end());

        for (size_t idx = 0; idx < worklist.size(); idx++) {
            size_t x = worklist[idx];

            for (size_t y : nonBackPreds[x]) {
                size_t y_rep = dsu.find(y);

                if (!isAncestor(number[w], number[y_rep], last)) {
                    nodeInfos[w].type = kIrreducible;

                    if (std::find(nonBackPreds[w].begin(), nonBackPreds[w].end(), y_rep) == nonBackPreds[w].end()) {
                        nonBackPreds[w].push_back(y_rep);
                    }
                } else if (P.find(y_rep) == P.end() && y_rep != w) {
                    P.insert(y_rep);
                    worklist.push_back(y_rep);
                }
            }
        }

        for (size_t x : P) {
            nodeInfos[x].header = w;
            dsu.unite(x, w);
        }
        nodeInfos[w].header = w;
    }
}

void LoopAnalyzer::printResults() {
    std::map<size_t, std::set<size_t>> loopMembers;
    std::map<size_t, size_t> loopParent;
    std::vector<size_t> loopList;

    size_t n = nodeInfos.size();

    for (size_t i = 0; i < n; i++) {
        if (nodeInfos[i].header != 0 && nodeInfos[i].header != help::kMaxSizeT &&
            (nodeInfos[i].header != i || nodeInfos[i].type != kNonHeader)) {
            loopMembers[nodeInfos[i].header].insert(i);
        }
    }

    for (auto &loopId : loopMembers) {
        loopList.push_back(loopId.first);
    }

    std::sort(loopList.begin(), loopList.end(), [loopMembers](size_t a, size_t b) {
        return loopMembers.at(a).size() > loopMembers.at(b).size();
    });

    for (size_t i = 0; i < loopList.size(); i++) {
        size_t child = loopList[i];

        for (size_t j = 0; j < loopList.size(); j++) {
            if (i == j) {
                continue;
            }

            size_t parent = loopList[j];

            bool allInParent = true;
            for (size_t node : loopMembers[child]) {
                if (loopMembers[parent].find(node) == loopMembers[parent].end()) {
                    allInParent = false;
                    break;
                }
            }

            if (allInParent && loopMembers[parent].size() > loopMembers[child].size()) {
                loopParent[child] = parent;
                break;
            }
        }
        if (loopParent.find(child) == loopParent.end()) {
            loopParent[child] = 0;
        }
    }

    std::cout << "Loop blocks:\n";
    std::cout << "[0] -> {";
    bool first = true;
    for (size_t i = 0; i < n; i++) {
        if (nodeInfos[i].header == help::kMaxSizeT) {
            if (!first) {
                std::cout << ", ";
            }

            std::cout << nodeInfos[i].name;
            first = false;
        }
    }
    std::cout << "}\n";

    size_t loopNum = 1;
    std::map<size_t, size_t> idxToNum;
    for (size_t loopId : loopList) {
        idxToNum[loopId] = loopNum;
        std::cout << "[" << loopNum << "] -> {";

        bool first_inner = true;
        for (size_t node : loopMembers[loopId]) {
            if (!first_inner) {
                std::cout << ", ";
            }

            std::cout << nodeInfos[node].name;
            first_inner = false;
        }

        std::cout << "}, header : " << nodeInfos[loopId].name << ", ";
        printNodeType(nodeInfos[loopId].type);
        std::cout << std::endl;

        loopNum++;
    }

    std::cout << "Loop tree:\n";
    first = true;
    for (auto &p : loopParent) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << "{" << idxToNum[p.second] << "," << idxToNum[p.first] << "}";
    }
    std::cout << std::endl;
}

void printNodeType(NodeType type) {
    switch (type) {
        case kNonHeader :
            std::cout << "nonheader";
            break;
        case kReducible :
            std::cout << "reducible";
            break;
        case kIrreducible :
            std::cout << "irreducible";
            break;
        case kSelf :
            std::cout << "self";
            break;
        default :
            break;
    }
}

};
