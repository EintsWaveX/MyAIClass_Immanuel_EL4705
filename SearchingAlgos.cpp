#include <bits/stdc++.h>
#include <unordered_map>
using namespace std;

typedef pair<int, char> Edge; // (COST, NODE)
typedef pair<int, string> NodeCost, NodeHeuristic; // (COST, NODE) // (HEURISTIC, NODE)
struct AStar_Node {
    int F, G;
    string Name;
    vector<string> Path;
    bool operator > (const AStar_Node &Other) const { return F > Other.F; }
};

vector<char> BFS(unordered_map<char, vector<char>> &Graph, char Start, char Goal) {
    queue<vector<char>> Queue;
    unordered_set<char> Visited;

    Queue.push({Start});

    while (!Queue.empty()) {
        vector<char> Path = Queue.front();
        Queue.pop();

        char Node = Path.back();
        
        if (Node == Goal) return Path;
        if (Visited.find(Node) == Visited.end()) {
            Visited.insert(Node);

            for (char Neighbor : Graph[Node]) {
                vector<char> NewPath(Path);
                NewPath.push_back(Neighbor);
                Queue.push(NewPath);
            }
        }
    }

    return {};
}

// Recursive
bool _DFSUtil(unordered_map<char, vector<char>> &Graph, char Node, char Goal, unordered_set<char> &Visited, vector<char> &Path) {
    Path.push_back(Node);
    if (Node == Goal) return true;

    Visited.insert(Node);
    if (Graph.find(Node) != Graph.end()) {
        for (char Neighbor : Graph[Node]) {
            if (!Visited.count(Neighbor)) {
                if (_DFSUtil(Graph, Neighbor, Goal, Visited, Path)) return true;
            }
        }
    }

    Path.pop_back();
    return false;
}

vector<char> DFS(unordered_map<char, vector<char>> &Graph, char Start, char Goal) {
    unordered_set<char> Visited;
    vector<char> Path;

    bool Found = _DFSUtil(Graph, Start, Goal, Visited, Path);
    if (Found) return Path;
    else return {};
}

pair<vector<string>, int> UCS(unordered_map<string, vector<pair<string, int>>> &Graph, string Start, string Goal) {
    priority_queue<NodeCost, vector<NodeCost>, greater<NodeCost>> PriorityQueue;
    unordered_map<string, int> Distance;
    unordered_map<string, string> Parent;

    for (auto &KVPair : Graph) Distance[KVPair.first] = INT_MAX;
    Distance[Start] = 0;
    Parent[Start] = "";
    PriorityQueue.push({0, Start});

    while (!PriorityQueue.empty()) {
        auto [Cost, Node] = PriorityQueue.top();
        PriorityQueue.pop();

        if (Node == Goal) {
            vector<string> Path;
            for (string Current = Goal; !Current.empty(); Current = Parent[Current]) Path.push_back(Current);
            
            reverse(Path.begin(), Path.end());
            return {Path, Cost};
        }

        for (auto &[Neighbor, EdgeCost] : Graph[Node]) {
            int NewCost = Cost + EdgeCost;
            if (NewCost < Distance[Neighbor]) {
                Distance[Neighbor] = NewCost;
                Parent[Neighbor] = Node;
                PriorityQueue.push({NewCost, Neighbor});
            }
        }
    }

    return {{}, INT_MAX};
}

pair<vector<char>, int> Dijkstra(unordered_map<char, vector<Edge>> &Graph, char Start, char Goal) {
    priority_queue<pair<int, vector<char>>, vector<pair<int, vector<char>>>, greater<>> PriorityQueue;
    unordered_set<char> Visited;

    PriorityQueue.push({0, {Start}});

    while (!PriorityQueue.empty()) {
        auto [Cost, Path] = PriorityQueue.top();
        PriorityQueue.pop();
        char Node = Path.back();

        if (Node == Goal) return {Path, Cost};
        if (Visited.count(Node)) continue;

        Visited.insert(Node);

        for (auto [NeighborCost, Neighbor] : Graph[Node]) {
            if (!Visited.count(Neighbor)) {
                vector<char> NewPath = Path;
                NewPath.push_back(Neighbor);
                PriorityQueue.push({Cost + NeighborCost, NewPath});
            }
        }
    }

    return {{}, -1};
}

// BFS: Best First Search
pair<vector<string>, int> GreedyBFS(unordered_map<string, vector<string>> &Graph, unordered_map<string, int> &Heuristics, string Start, string Goal) {
    priority_queue<NodeHeuristic, vector<NodeHeuristic>, greater<NodeHeuristic>> PriorityQueue;
    unordered_set<string> Visited;
    unordered_map<string, string> Parent;

    PriorityQueue.push({Heuristics[Start], Start});
    Parent[Start] = "";

    while (!PriorityQueue.empty()) {
        auto [Heuristic, Node] = PriorityQueue.top();
        PriorityQueue.pop();

        if (Node == Goal) {
            vector<string> Path;
            for (string Current = Goal; !Current.empty(); Current = Parent[Current]) Path.push_back(Current);
            reverse(Path.begin(), Path.end());
            return {Path, Heuristics[Node]};
        }

        if (Visited.count(Node)) continue;
        Visited.insert(Node);

        for (auto &Neighbor : Graph[Node]) {
            if (!Visited.count(Neighbor)) {
                Parent[Neighbor] = Node;
                PriorityQueue.push({Heuristics[Neighbor], Neighbor});
            }
        }
    }

    return {{}, -1};
}

pair<vector<string>, int> AStar(unordered_map<string, vector<pair<string, int>>> &Graph, unordered_map<string, int> &Heuristics, string Start, string Goal) {
    priority_queue<AStar_Node, vector<AStar_Node>, greater<AStar_Node>> PriorityQueue;
    unordered_set<string> Visited;

    PriorityQueue.push({Heuristics[Start], 0, Start, {Start}});
    while (!PriorityQueue.empty()) {
        AStar_Node Current = PriorityQueue.top();
        PriorityQueue.pop();

        if (Current.Name == Goal) return {Current.Path, Current.G};
        if (Visited.count(Current.Name)) continue;
        Visited.insert(Current.Name);

        for (auto &[Neighbor, EdgeCost] : Graph[Current.Name]) {
            if (!Visited.count(Neighbor)) {
                int New_G = Current.G + EdgeCost;
                int New_F = New_G + Heuristics[Neighbor];
                auto New_Path = Current.Path;
                New_Path.push_back(Neighbor);
                PriorityQueue.push({New_F, New_G, Neighbor, New_Path});

                cout << "New f(): " << New_F << ", " << "New g(): " << New_G << ", " << "Neighboring Node: " << Neighbor << "\nVisited Paths: ";
                for (auto s : New_Path) cout << s << " ";
                cout << "\n";
            }
        }
    }

    return {{}, INT_MAX};
}

// #define APPLY_BFS
// #define APPLY_DFS
// #define APPLY_UCS
// #define APPLY_DIJKSTRA
// #define APPLY_GREEDY_BFS
#define APPLY_A_STAR
// #define APPLY_GRAPH_S

int main(void) {
    unordered_map<char, vector<char>> B_D_Graph = {
        {'A', {'B', 'C'}},
        {'B', {'D'}},
        {'C', {'E'}},
        {'D', {}},
        {'E', {}}
    };
    unordered_map<string, vector<pair<string, int>>> U_Graph = {
        {"A", {{"B", 1}, {"C", 4}}},
        {"B", {{"C", 2}, {"D", 5}}},
        {"C", {{"D", 1}}},
        {"D", {}}
    };
    unordered_map<char, vector<Edge>> DIJKSTRA_Graph = {
        {'A', {{2, 'B'}, {1, 'C'}}},
        {'B', {{5, 'D'}}},
        {'C', {{2, 'E'}}},
        {'D', {}},
        {'E', {}}
    };

    unordered_map<string, vector<string>> G_BFS_Graph = {
        {"A", {"B", "D", "G"}},
        {"B", {"C", "D"}},
        {"C", {"E"}},
        {"D", {"E"}},
        {"E", {"G"}},
        {"G", {}}
    };
    unordered_map<string, int> G_BFS_Heuristics = {
        {"A", 10},  {"B", 8}, {"C", 5},
        {"D", 7},   {"E", 3}, {"G", 0}
    };

    unordered_map<string, vector<pair<string, int>>> AStar_Graph = {
        {"S", {{"A", 3}, {"D", 2}}},
        {"A", {{"B", 5}, {"C", 10}}},
        {"D", {{"B", 1}, {"E", 4}}},
        {"B", {{"C", 2}, {"E", 1}}},
        {"E", {{"G", 3}}},
        {"C", {}}
    };
    unordered_map<string, int> AStar_Heuristics = {
        {"S", 7},
        {"A", 9}, {"B", 4}, {"C", 2},
        {"D", 5}, {"E", 3}, {"G", 0}
    };
    
#if defined(APPLY_BFS)

    vector<char> Result_BFS = BFS(B_D_Graph, 'A', 'E');
    if (!Result_BFS.empty()) {
        for (char Node : Result_BFS) cout << Node << " ";
        cout << endl;
    }

#endif

#if defined(APPLY_DFS)

    vector<char> Result_DFS = DFS(B_D_Graph, 'A', 'E');
    if (!Result_DFS.empty()) {
        for (char Node : Result_DFS) cout << Node << " ";
        cout << endl;
    }

#endif

#if defined(APPLY_UCS)
    
    auto [U_Path, U_Cost] = UCS(U_Graph, "A", "D");
    cout << "UCS: ";
    for (auto &n : U_Path) cout << n << " ";
    cout << "(cost = " << U_Cost << ")" << endl;

#endif

#if defined(APPLY_DIJKSTRA)

    auto [D_Path, D_Cost] = Dijkstra(DIJKSTRA_Graph, 'A', 'E');
    cout << "Dijkstra: ";
    for (char c : D_Path) cout << c << " ";
    cout << "(cost = " << D_Cost << ")" << endl;

#endif

#if defined(APPLY_GREEDY_BFS)

    auto [path, h_val] = GreedyBFS(G_BFS_Graph, G_BFS_Heuristics, "A", "E");
    cout << "Greedy Path: ";
    for (auto &n : path) cout << n << " ";
    cout << endl;

#endif

#if defined(APPLY_A_STAR)

    auto [path, cost] = AStar(AStar_Graph, AStar_Heuristics, "S", "G");

    cout << "A* Path: ";
    for (auto &n : path) cout << n << " ";
    cout << "\nTotal Path Cost (g): " << cost;
    cout << "\nFinal f = g + h = " << cost + AStar_Heuristics[path.back()] << endl;

#endif

#if defined(APPLY_GRAPH_S)

#endif

    return 0;
}