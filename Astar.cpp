#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <unordered_map>
#include <functional>

using namespace std;

// 定义一个节点
struct Node {
    int x, y;      // 坐标
    int g, h;      // g: 从起点到当前节点的实际距离，h: 从当前节点到目标的启发式距离
    Node* parent;  // 指向父节点的指针

    Node(int x, int y, int g = 0, int h = 0, Node* parent = nullptr)
        : x(x), y(y), g(g), h(h), parent(parent) {}

    // 计算f(n) = g(n) + h(n)
    int f() const { return g + h; }

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }
};

// 为Node结构体实现哈希函数，以便在unordered_map中使用
struct NodeHash {
    size_t operator()(const Node& node) const {
        return hash<int>()(node.x) ^ hash<int>()(node.y);
    }
};

// A*算法实现
class AStar {
public:
    AStar(int width, int height, const Node& start, const Node& goal)
        : width(width), height(height), start(start), goal(goal) {}

    vector<Node> findPath() {
        // 开放列表
        priority_queue<Node, vector<Node>, function<bool(Node, Node)>> openList(
            [](const Node& a, const Node& b) { return a.f() > b.f(); });

        unordered_map<Node, bool, NodeHash> closedList;
        openList.push(start);

        while (!openList.empty()) {
            Node current = openList.top();
            openList.pop();

            // 如果当前节点是目标节点，构造路径并返回
            if (current == goal) {
                return reconstructPath(&current);
            }

            // 将当前节点加入闭合列表
            closedList[current] = true;

            // 遍历当前节点的邻居
            for (auto& neighbor : getNeighbors(current)) {
                if (closedList[neighbor]) continue; // 如果已被检查过，跳过

                int tentativeG = current.g + 1; // 假设每个移动的成本为1
                if (!isInList(openList, neighbor) || tentativeG < neighbor.g) {
                    neighbor.g = tentativeG;
                    neighbor.h = heuristic(neighbor);
                    neighbor.parent = &current;
                    openList.push(neighbor);
                }
            }
        }

        return {}; // 没有路径
    }

private:
    int width, height;
    Node start, goal;

    // 判断一个节点是否在开放列表中
    bool isInList(priority_queue<Node, vector<Node>, function<bool(Node, Node)>>& openList, const Node& node) {
        priority_queue<Node, vector<Node>, function<bool(Node, Node)>> temp = openList;
        while (!temp.empty()) {
            if (temp.top() == node) return true;
            temp.pop();
        }
        return false;
    }

    // 启发式函数：曼哈顿距离
    int heuristic(const Node& node) {
        return abs(node.x - goal.x) + abs(node.y - goal.y);
    }

    // 获取当前节点的邻居节点
    vector<Node> getNeighbors(const Node& node) {
        vector<Node> neighbors;

        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (auto& dir : directions) {
            int nx = node.x + dir[0];
            int ny = node.y + dir[1];

            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                neighbors.push_back(Node(nx, ny));
            }
        }

        return neighbors;
    }

    // 从目标节点反向重建路径
    vector<Node> reconstructPath(Node* current) {
        vector<Node> path;
        while (current != nullptr) {
            path.push_back(*current);
            current = current->parent;
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

int main() {
    Node start(0, 0);
    Node goal(5, 5);

    AStar astar(6, 6, start, goal);
    vector<Node> path = astar.findPath();

    if (!path.empty()) {
        cout << "Path found:" << endl;
        for (auto& node : path) {
            cout << "(" << node.x << ", " << node.y << ") ";
        }
        cout << endl;
    } else {
        cout << "No path found." << endl;
    }

    return 0;
}
