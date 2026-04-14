#pragma once

#include <vector>
#include <map>

#include "help.hpp"

namespace al {

enum NodeType {
    kNonHeader,
    kReducible,
    kIrreducible,
    kSelf
};

struct NodeInfo {
    size_t header;
    NodeType type;
    std::string name;
};

class DSU {
private:
    std::vector<size_t> parent;

public:
    DSU(size_t n)
        :parent(n) {
        for (size_t i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    size_t find(size_t x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(size_t x, size_t y) {
        size_t px = find(x);
        size_t py = find(y);
        if (px != py) {
            parent[px] = py;
        }
    }
};

class LoopAnalyzer {
private:
    std::vector<std::vector<size_t>> graph;
    std::vector<NodeInfo> nodeInfos;
    std::map<std::string, size_t> nameToIdx;
    size_t startIdx, stopIdx;

    bool isAncestor(size_t w, size_t v, std::vector<size_t> &last) {
        return (w <= v && v <= last[w]);
    }

    void dfs(size_t a, size_t &current, std::vector<size_t> &number, std::vector<size_t> &last) {
        number[a] = current;
        size_t myNumber = current++;

        for (size_t b : graph[a]) {
            if (number[b] == help::kMaxSizeT) {
                dfs(b, current, number, last);
            }
        }

        last[myNumber] = current - 1;
    }

public:
    LoopAnalyzer()
        :graph(), nodeInfos(), nameToIdx(), startIdx(0), stopIdx(0) {}

    size_t addNode(const std::string &name) {
        if (nameToIdx.find(name) != nameToIdx.end()) {
            return nameToIdx[name];
        }

        size_t idx = nodeInfos.size();
        nameToIdx[name] = idx;
        nodeInfos.push_back({help::kMaxSizeT, kNonHeader, name});

        return idx;
    }

    void addEdge(size_t from, size_t to) {
        while (graph.size() <= from) {
            graph.push_back(std::vector<size_t>());
        }

        graph[from].push_back(to);
    }

    void setStartStop(const std::string &start, const std::string &stop) {
        startIdx = addNode(start);
        stopIdx = addNode(stop);
    }

    void analyzeLoops();

    void printResults();

};

void printNodeType(NodeType type);

};
