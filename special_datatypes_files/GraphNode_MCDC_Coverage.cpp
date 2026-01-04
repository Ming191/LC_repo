#include <bits/stdc++.h>
#include <vector>
#include <iostream>
#include <string>
#include <map>
#include <set>
#include <unordered_map>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

// Custom struct for graph node
struct GraphNode {
    int id;
    int value;
    string label;
    vector<GraphNode*> neighbors;
    bool isVisited;
    bool isActive;
    int depth;
    
    GraphNode() : id(0), value(0), label(""), isVisited(false), isActive(true), depth(0) {}
    GraphNode(int i, int v, string l) : id(i), value(v), label(l), isVisited(false), isActive(true), depth(0) {}
    
    void addNeighbor(GraphNode* node) {
        neighbors.push_back(node);
    }
};

// Custom class for complex graph operations with extensive branching
class GraphProcessor {
private:
    unordered_map<int, GraphNode*> nodes;
    bool isDirected;
    int nodeCount;
    
public:
    GraphProcessor(bool directed = false) : isDirected(directed), nodeCount(0) {}
    
    void addNode(GraphNode* node) {
        nodes[node->id] = node;
        nodeCount++;
    }
    
    // Complex path validation with multiple MC/DC conditions
    // Returns: 0=valid, 1=invalid nodes, 2=cycle detected, 3=disconnected, 4=constraints violated
    int validatePath(vector<int> path, bool allowCycles, bool checkActive, int maxDepth) {
        // Branch 1: Empty path
        if (path.empty()) {
            cout << "Error: Empty path" << endl;
            return 1;
        }
        
        // Branch 2: Single node path
        if (path.size() == 1) {
            if (nodes.find(path[0]) == nodes.end()) {
                cout << "Error: Node not found" << endl;
                return 1;
            }
            return 0;
        }
        
        set<int> visitedInPath;
        
        // Validate each edge in path
        for (int i = 0; i < path.size() - 1; i++) {
            int current = path[i];
            int next = path[i + 1];
            
            // Branch 3: Check if nodes exist
            if (nodes.find(current) == nodes.end() || nodes.find(next) == nodes.end()) {
                cout << "Error: Node " << current << " or " << next << " not found" << endl;
                return 1;
            }
            
            GraphNode* currNode = nodes[current];
            GraphNode* nextNode = nodes[next];
            
            // Branch 4: MC/DC - Check active status if required
            // Condition: checkActive AND (!currNode->isActive OR !nextNode->isActive)
            if (checkActive && (!currNode->isActive || !nextNode->isActive)) {
                cout << "Error: Inactive node in path" << endl;
                return 4;
            }
            
            // Branch 5: Check if edge exists
            bool edgeExists = false;
            for (GraphNode* neighbor : currNode->neighbors) {
                if (neighbor->id == next) {
                    edgeExists = true;
                    break;
                }
            }
            
            if (!edgeExists) {
                cout << "Error: No edge between " << current << " and " << next << endl;
                return 3;
            }
            
            // Branch 6: MC/DC - Cycle detection
            // Condition: !allowCycles AND (visitedInPath.find(next) != visitedInPath.end())
            if (!allowCycles && visitedInPath.find(next) != visitedInPath.end()) {
                cout << "Error: Cycle detected at node " << next << endl;
                return 2;
            }
            
            visitedInPath.insert(current);
            
            // Branch 7: MC/DC - Depth constraint
            // Condition: (maxDepth > 0) AND (currNode->depth > maxDepth OR nextNode->depth > maxDepth)
            if (maxDepth > 0 && (currNode->depth > maxDepth || nextNode->depth > maxDepth)) {
                cout << "Error: Path exceeds max depth " << maxDepth << endl;
                return 4;
            }
        }
        
        cout << "Path is valid" << endl;
        return 0;
    }
    
    // Complex graph traversal with multiple decision points
    bool canReach(int startId, int targetId, bool useActiveOnly, bool allowBacktrack, int maxSteps) {
        // Branch 1: Validate start and target nodes exist
        if (nodes.find(startId) == nodes.end() || nodes.find(targetId) == nodes.end()) {
            cout << "Error: Invalid start or target node" << endl;
            return false;
        }
        
        // Branch 2: Start equals target
        if (startId == targetId) {
            cout << "Success: Start equals target" << endl;
            return true;
        }
        
        GraphNode* start = nodes[startId];
        GraphNode* target = nodes[targetId];
        
        // Branch 3: MC/DC - Check if start is accessible
        // Condition: useActiveOnly AND !start->isActive
        if (useActiveOnly && !start->isActive) {
            cout << "Error: Start node is inactive" << endl;
            return false;
        }
        
        // BFS with constraints
        queue<pair<GraphNode*, int>> q;  // node, steps
        set<int> visited;
        
        q.push({start, 0});
        visited.insert(startId);
        
        while (!q.empty()) {
            auto [current, steps] = q.front();
            q.pop();
            
            // Branch 4: Check max steps constraint
            if (maxSteps > 0 && steps >= maxSteps) {
                continue;
            }
            
            // Explore neighbors
            for (GraphNode* neighbor : current->neighbors) {
                // Branch 5: MC/DC - Active node filtering
                // Condition: useActiveOnly AND !neighbor->isActive
                if (useActiveOnly && !neighbor->isActive) {
                    continue;
                }
                
                // Branch 6: Found target
                if (neighbor->id == targetId) {
                    cout << "Success: Target reached in " << (steps + 1) << " steps" << endl;
                    return true;
                }
                
                // Branch 7: MC/DC - Backtracking logic
                // Condition: !allowBacktrack AND (visited.find(neighbor->id) != visited.end())
                if (!allowBacktrack && visited.find(neighbor->id) != visited.end()) {
                    continue;
                }
                
                // Branch 8: Add to queue if not visited or backtracking allowed
                if (visited.find(neighbor->id) == visited.end()) {
                    visited.insert(neighbor->id);
                    q.push({neighbor, steps + 1});
                } else if (allowBacktrack) {
                    q.push({neighbor, steps + 1});
                }
            }
        }
        
        cout << "Error: Target not reachable" << endl;
        return false;
    }
    
    // Complex subgraph analysis with nested conditions
    int analyzeSubgraph(vector<int> nodeIds, bool requireConnected, bool checkBalance, int minSize) {
        // Branch 1: Size validation
        if (nodeIds.size() < minSize) {
            cout << "Error: Subgraph too small (min " << minSize << ")" << endl;
            return -1;
        }
        
        // Branch 2: Validate all nodes exist
        for (int id : nodeIds) {
            if (nodes.find(id) == nodes.end()) {
                cout << "Error: Node " << id << " not found" << endl;
                return -1;
            }
        }
        
        set<int> nodeSet(nodeIds.begin(), nodeIds.end());
        int internalEdges = 0;
        int externalEdges = 0;
        int totalValue = 0;
        
        // Analyze edges and values
        for (int id : nodeIds) {
            GraphNode* node = nodes[id];
            totalValue += node->value;
            
            for (GraphNode* neighbor : node->neighbors) {
                if (nodeSet.find(neighbor->id) != nodeSet.end()) {
                    internalEdges++;
                } else {
                    externalEdges++;
                }
            }
        }
        
        // Branch 3: MC/DC - Connectivity check
        // Condition: requireConnected AND (internalEdges < nodeIds.size() - 1)
        if (requireConnected && internalEdges < (int)nodeIds.size() - 1) {
            cout << "Error: Subgraph not connected" << endl;
            return -1;
        }
        
        // Branch 4: MC/DC - Balance check  
        // Condition: checkBalance AND (abs(internalEdges - externalEdges) > nodeIds.size())
        if (checkBalance && abs(internalEdges - externalEdges) > (int)nodeIds.size()) {
            cout << "Warning: Subgraph unbalanced (internal=" << internalEdges 
                 << ", external=" << externalEdges << ")" << endl;
        }
        
        // Branch 5: Density classification
        int maxPossibleEdges = nodeIds.size() * (nodeIds.size() - 1);
        if (!isDirected) {
            maxPossibleEdges /= 2;
        }
        
        double density = 0.0;
        if (maxPossibleEdges > 0) {
            density = (double)internalEdges / maxPossibleEdges;
        }
        
        // Branch 6: Classification based on density
        if (density >= 0.8) {
            cout << "Subgraph type: Dense (density=" << density << ")" << endl;
            return 3;  // Dense
        } else if (density >= 0.5) {
            cout << "Subgraph type: Moderate (density=" << density << ")" << endl;
            return 2;  // Moderate
        } else if (density >= 0.2) {
            cout << "Subgraph type: Sparse (density=" << density << ")" << endl;
            return 1;  // Sparse
        } else {
            cout << "Subgraph type: Very sparse (density=" << density << ")" << endl;
            return 0;  // Very sparse
        }
    }
    
    // Complex optimization with multiple criteria
    vector<int> findOptimalPath(int startId, int endId, bool minimizeCost, bool preferActive, bool avoidHighValue) {
        vector<int> result;
        
        // Branch 1: Validation
        if (nodes.find(startId) == nodes.end() || nodes.find(endId) == nodes.end()) {
            cout << "Error: Invalid nodes" << endl;
            return result;
        }
        
        // Branch 2: Trivial case
        if (startId == endId) {
            result.push_back(startId);
            return result;
        }
        
        // Priority queue for Dijkstra-like algorithm
        // Format: (cost, nodeId, path)
        priority_queue<tuple<double, int, vector<int>>, 
                      vector<tuple<double, int, vector<int>>>, 
                      greater<tuple<double, int, vector<int>>>> pq;
        
        set<int> visited;
        pq.push({0.0, startId, {startId}});
        
        while (!pq.empty()) {
            auto [cost, currentId, path] = pq.top();
            pq.pop();
            
            // Branch 3: Found destination
            if (currentId == endId) {
                cout << "Optimal path found with cost " << cost << endl;
                return path;
            }
            
            // Branch 4: Skip if visited
            if (visited.find(currentId) != visited.end()) {
                continue;
            }
            visited.insert(currentId);
            
            GraphNode* current = nodes[currentId];
            
            for (GraphNode* neighbor : current->neighbors) {
                // Branch 5: Skip if already in path
                if (find(path.begin(), path.end(), neighbor->id) != path.end()) {
                    continue;
                }
                
                double edgeCost = 1.0;
                
                // Branch 6: MC/DC - Cost calculation based on preferences
                // Condition: minimizeCost AND neighbor->value > 100
                if (minimizeCost && neighbor->value > 100) {
                    edgeCost += neighbor->value * 0.1;
                }
                
                // Branch 7: MC/DC - Active preference penalty
                // Condition: preferActive AND !neighbor->isActive
                if (preferActive && !neighbor->isActive) {
                    edgeCost += 50.0;
                }
                
                // Branch 8: MC/DC - High value avoidance
                // Condition: avoidHighValue AND neighbor->value > 500
                if (avoidHighValue && neighbor->value > 500) {
                    edgeCost += 100.0;
                }
                
                // Branch 9: Add neighbor to queue
                vector<int> newPath = path;
                newPath.push_back(neighbor->id);
                pq.push({cost + edgeCost, neighbor->id, newPath});
            }
        }
        
        cout << "No path found" << endl;
        return result;
    }
};