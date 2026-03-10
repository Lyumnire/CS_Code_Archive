//环境: C++11 
#include<bits/stdc++.h>
using namespace std;

#define MAX_USERS 100
#define INF 1e9  // 表示不可达

// 用户结构体
struct User {
    string id;
    string username;
    string password;
    int age;
};

// 图结构（邻接矩阵实现）
struct Graph {
    float adjMatrix[MAX_USERS][MAX_USERS];
    int numUsers;
    vector<User> users;
};

// 读取用户信息并生成图
void loadUsers(Graph &g, const string &filename) {
    ifstream fin(filename); //从filename文件中读取数据 
    if (!fin) { //文件不存在 
        cerr << "无法打开文件: " << filename << endl;
        exit(1);
    }
    string id, username, password;
    int age;
    while (fin >> id >> username >> password >> age) {
        g.users.push_back({id, username, password, age}); //存取用户信息 
    }
    g.numUsers = g.users.size(); //更新用户数量 

    // 生成随机对称邻接矩阵（亲密度）
    for (int i = 0; i < g.numUsers; ++i) {
        for (int j = 0; j < g.numUsers; ++j) {
            if (i == j)
                g.adjMatrix[i][j] = 0;
            else { //生成随机亲密度 
                float intimacy = (float(rand()) / RAND_MAX) * 0.9 + 0.1;
                g.adjMatrix[i][j] = g.adjMatrix[j][i] = round(intimacy * 100) / 100.0;
            }
        }
    }
}

// 显示所有用户
void showUsers(const Graph &g) {
    cout << "编号\t\t用户名\t\t密码\t\t年龄\n";
    for (int i = 0 ; i < g.numUsers ; i ++ ) { //遍历 
    	User u = g.users[i] ;
        cout << u.id << "\t" << u.username << "\t" << u.password << "\t" << u.age << "\n";
    }
}

// 打印邻接矩阵（亲密度矩阵）
void printMatrix(const Graph &g) {
    cout << "\n亲密度邻接矩阵：\n";
    cout << fixed << setprecision(2);
    cout << setw(12) << " ";
    for (int i = 0; i < g.numUsers; ++i)
        cout << setw(8) << g.users[i].username <<" " ;
    cout << endl;
    for (int i = 0; i < g.numUsers; ++i) {
        cout << setw(12) << g.users[i].username;
        for (int j = 0; j < g.numUsers; ++j) {
            cout << setw(10) << g.adjMatrix[i][j];
        }
        cout << endl;
    }
}
// DFS遍历
void DFSUtil(const Graph &g, int v, vector<bool> &visited) {
    visited[v] = true;
    cout << g.users[v].username << " ";
    for (int i = 0; i < g.numUsers; ++i) {
        if (!visited[i] && g.adjMatrix[v][i] > 0 && g.adjMatrix[v][i] < INF)
            DFSUtil(g, i, visited);
    }
}

void DFS(const Graph &g, int start) {
    vector<bool> visited(g.numUsers, false);
    cout << "DFS结果：";
    DFSUtil(g, start, visited);
    cout << endl;
}

// BFS遍历
void BFS(const Graph &g, int start) {
    vector<bool> visited(g.numUsers, false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    cout << "BFS结果：";
    while (!q.empty()) {
        int v = q.front(); q.pop();
        cout << g.users[v].username << " ";
        for (int i = 0; i < g.numUsers; ++i) {
            if (!visited[i] && g.adjMatrix[v][i] > 0 && g.adjMatrix[v][i] < INF) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}

// BFS找距离为K的用户,一条边的距离视为1，非权值大小 
void BFS_K(const Graph &g , int start,int K) {
    vector<bool> visited(g.numUsers, false);
    queue<pair<int, int> > q;
    visited[start] = true;
    q.push({start, 0});
    cout << "距序号 "<<start<<" 的用户为 " << K << " 的用户：";
    while (!q.empty()) {
        pair<int, int> front = q.front(); q.pop();
		int v = front.first;
		int dist = front.second;
        if (dist == K)
            cout << g.users[v].username << " ";
        else if (dist < K) {
            for (int i = 0; i < g.numUsers; ++i) {
                if (!visited[i] && g.adjMatrix[v][i] > 0 && g.adjMatrix[v][i] < INF) {
                    visited[i] = true;
                    q.push({i, dist + 1});
                }
            }
        }
    }
    cout << endl;
}

// Prim算法求最小生成树
void primMST(const Graph &g) {
    int n = g.numUsers;
    vector<float> key(n, INF);
    vector<int> parent(n, -1);
    vector<bool> inMST(n, false);
    key[0] = 0;

    for (int count = 0; count < n - 1; ++count) {
        float minKey = INF;
        int u = -1;
        for (int v = 0; v < n; ++v)
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        inMST[u] = true;

        for (int v = 0; v < n; ++v) {
            if (g.adjMatrix[u][v] && !inMST[v] && g.adjMatrix[u][v] < key[v]) {
                key[v] = g.adjMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\n最小生成树边：\n";
    float total = 0;
    for (int i = 1; i < n; ++i) {
        cout << g.users[parent[i]].username << " - " << g.users[i].username << " : " << g.adjMatrix[i][parent[i]] << "\n";
        total += g.adjMatrix[i][parent[i]];
    }
    cout << "总亲密度权重：" << total << endl;
}

// Floyd算法：所有节点间最短路径
void floyd(const Graph &g) {
    int n = g.numUsers;
    float dist[MAX_USERS][MAX_USERS];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            dist[i][j] = g.adjMatrix[i][j];

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    cout << "\n任意两点间最短亲密度路径矩阵：\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            cout << setw(6) << dist[i][j];
        cout << endl;
    }
}

// Dijkstra算法：两个用户间最短路径
void dijkstra(const Graph &g, int start, int end) {
    int n = g.numUsers;
    vector<float> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> visited(n, false);
    dist[start] = 0;

    for (int i = 0; i < n; ++i) {
        int u = -1;
        float minDist = INF;
        for (int j = 0; j < n; ++j)
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < n; ++v) {
            if (!visited[v] && dist[u] + g.adjMatrix[u][v] < dist[v]) {
                dist[v] = dist[u] + g.adjMatrix[u][v];
                prev[v] = u;
            }
        }
    }

    cout << "从 " << g.users[start].username << " 到 " << g.users[end].username << " 的最短路径长度为：" << dist[end] << endl;
    cout << "路径为：";
    vector<int> path;
    for (int at = end; at != -1; at = prev[at]) path.push_back(at);
    for (int i = path.size() - 1; i >= 0; --i)
        cout << g.users[path[i]].username << (i ? " -> " : "\n");
}

//添加好友 
void addFriend(Graph &g){
	int u1 ,u2 ;
	cin >>u1 >>u2 ;
	
    if(u1 < 0 || u2 < 0 || u1 >=g.numUsers || u2 >= g.numUsers){
    	cout << "ERROR: 用户编号无效"<< endl ;
		return ;
		 
	}else if(u1 == u2){
		cout << "ERROR: 不能添加自己为好友"<<endl ;
		return ;
		 
	}
	float intimacy = (float(rand()) / RAND_MAX) * 0.9 + 0.1;
    g.adjMatrix[u1][u2] = g.adjMatrix[u2][u1] = round(intimacy * 100) / 100.0;
    cout << "SUCCESS: 好友添加成功，亲密度为: " <<  g.adjMatrix[u1][u2] << endl ;
}

//删除好友 
void removeFriend(Graph &g){
	int u1 ,u2 ;
	cin >> u1 >> u2 ;
	
	if(u1 < 0 || u2 < 0 || u1 >= g.numUsers || u2 >= g.numUsers){
    	cout << "ERROR: 用户编号无效"<< endl ;
		return ;		
	}
    g.adjMatrix[u1][u2] = g.adjMatrix[u2][u1] = 0 ; //不再是好友 
    cout << "SUCCESS: 已删除好友关系" << endl ;
}
//添加用户 
void addUser(Graph &g) {
    if (g.numUsers >= MAX_USERS) {
        cout << "ERROR: 用户数已达上限（100人）" << endl;
        return;
    }

    User u;
    cout << "请输入用户编号：";
    cin >> u.id;
    cout << "请输入用户名：";
    cin >> u.username;
    cout << "请输入密码：";
    cin >> u.password;
    cout << "请输入年龄：";
    cin >> u.age;

    // 添加用户信息
    g.users.push_back(u);

    // 初始化新用户与已有用户的亲密度
    for (int i = 0; i <= g.numUsers; ++i) {
        if (i == g.numUsers) {
            g.adjMatrix[i][i] = 0; // 自己和自己不连
        } else {
            float intimacy = 0.1f + static_cast<float>(rand()) / RAND_MAX * 0.9f; // (0.1, 1.0)
            g.adjMatrix[i][g.numUsers] = intimacy;
            g.adjMatrix[g.numUsers][i] = intimacy;
        }
    }

    g.numUsers++;
    cout << "SUCCESS: 用户添加成功，总用户数 = " << g.numUsers << endl;
}
//删除用户
 void deleteUser(Graph &g) {
    string delID;
    cout << "请输入要删除的用户编号：";
    cin >> delID;

    int index = -1;
    for (int i = 0; i < g.numUsers; ++i) {
        if (g.users[i].id == delID) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "ERROR: 未找到该用户" << endl;
        return;
    }

    // 移除用户信息（向前覆盖）
    for (int i = index; i < g.numUsers - 1; ++i) {
        g.users[i] = g.users[i + 1];
    }

    // 删除邻接矩阵的行和列
    for (int i = index; i < g.numUsers - 1; ++i) {
        for (int j = 0; j < g.numUsers; ++j) {
            g.adjMatrix[i][j] = g.adjMatrix[i + 1][j]; // 行上移
        }
    }

    for (int j = index; j < g.numUsers - 1; ++j) {
        for (int i = 0; i < g.numUsers - 1; ++i) {
            g.adjMatrix[i][j] = g.adjMatrix[i][j + 1]; // 列左移
        }
    }

    g.numUsers--;
    cout << "SUCCESS: 用户删除成功，当前用户数 = " << g.numUsers << endl;
}

// 好友亲密度排行榜：按亲密度从高到低显示所有边（权重小的排前面）
void showFriendshipRanking(const Graph &g) {
    struct Edge {
        int u, v;
        float weight;
    };
    vector<Edge> edges;

    for (int i = 0; i < g.numUsers; ++i) {
        for (int j = i + 1; j < g.numUsers; ++j) {
            if (g.adjMatrix[i][j] < INF && g.adjMatrix[i][j] > 0) {
                edges.push_back({i, j, g.adjMatrix[i][j]});
            }
        }
    }

    // 按权重升序排序（即亲密度从高到低）
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.weight < b.weight;
    });

    cout << "\n========== *好友亲密度排行榜* ==========\n";
    cout << left<< setw(15) <<"排名"<< setw(15) << "用户A" << setw(15) << "用户B" << "亲密度\n";
    int rank = 1 ;
    for (const auto &e : edges) {
        cout << left << setw(15) << rank <<setw(15) << g.users[e.u].username
             << setw(15) << g.users[e.v].username
             << fixed << setprecision(2) << e.weight << endl;
        rank ++ ;
    }
}
//修改亲密度 
void changeFriendship(Graph &g){
	int u1 ,u2 ;
	cin >> u1 >> u2 ;
	if(u1<0 || u1 >= g.numUsers || u1<0 || u1 >= g.numUsers){
		cout << "ERROR: 用户序号无效\n" ; 
		return;
	}
	float q;
	cout << "请输入亲密度: " ; 
	cin >> q ;
	if(q<0.1 || q>1.0 ){
		cout << "ERROR: 超出阈值（0.1,1.0）,请重新尝试\n";
		return ; 
	}
	g.adjMatrix[u1][u2] = g.adjMatrix[u2][u1] = q ;
	cout <<"SUCCESS: 亲密度修改成功\n" ;
	 
}
//查询好友亲密度 
void checkFriendship(Graph &g){
	int u1 , u2;
	cin >> u1 >> u2 ;
	if(u1<0 || u1 >= g.numUsers || u1<0 || u1 >= g.numUsers){
		cout << "ERROR: 用户序号无效\n" ; 
		return;
	}
	float ans = g.adjMatrix[u1][u2] ;
	if(ans < 0.1 || ans > 1 ){
		cout <<"ERROR: 这两位用户还不是好友\n" ;
		return ; 
	}
	cout << fixed << setprecision(2) ; 
	cout << "SUCCESS: 这两位用户的亲密度为: " << ans << endl ;
}
// 菜单界面
void menu(Graph &g) {
    while (true) {
        cout << "\n====== **小型社交网络系统** ======\n";
        cout << "1. 显示所有用户信息\n";
        cout << "2. 显示亲密度邻接矩阵\n";
        cout << "3. DFS遍历好友图\n";
        cout << "4. BFS遍历好友图\n";
        cout << "5. 查找与用户距离为K的用户\n";
        cout << "6. 生成最小生成树（Prim）\n";
        cout << "7. 所有用户之间最短路径（Floyd）\n";
        cout << "8. 两用户之间最短路径（Dijkstra）\n";
        cout << "9. 添加好友\n" ;
        cout << "10. 删除好友\n";
        cout << "11. 添加用户\n" ;
        cout << "12. 删除用户\n" ;
        cout << "13. 好友亲密度排行榜\n";
        cout << "14. 修改亲密度\n";
        cout << "15. 查询好友亲密度\n" ;
        cout << "0. 退出\n";
        cout << "请选择操作：";
        int choice;
        cin >> choice;

        if (choice == 0) break;
        int idx, idx2, k;
        switch (choice) {
            case 1: showUsers(g); break;
            case 2: printMatrix(g); break;
            case 3: cout << "输入起始用户序号 (0-" << g.numUsers - 1 << "): "; cin >> idx; DFS(g, idx); break;
            case 4: cout << "输入起始用户序号 (0-" << g.numUsers - 1 << "): "; cin >> idx; BFS(g, idx); break;
            case 5: cout << "输入用户编号和距离K："; cin >> idx >> k ; BFS_K(g, idx, k); break;
            case 6: primMST(g); break;
            case 7: floyd(g); break;
            case 8: cout << "输入起始用户序号和目标用户序号 (0-" << g.numUsers - 1 << "): "; cin >> idx >> idx2; dijkstra(g, idx, idx2); break;
            case 9: cout << "请输入两个用户的序号 (0-" << g.numUsers - 1 << "): ";addFriend(g); break;
            case 10:cout << "请输入两个用户的序号 (0-" << g.numUsers - 1 << "): " ;removeFriend(g); break;
            case 11:addUser(g); break;
            case 12:deleteUser(g); break;
            case 13:showFriendshipRanking(g); break;
            case 14: cout << "请输入两个用户的序号 (0-" << g.numUsers - 1 << "): ";changeFriendship(g); break;
            case 15: cout << "请输入两个用户的序号 (0-" << g.numUsers - 1 << "): ";checkFriendship(g); break;
            default: cout << "无效操作\n"; break;
        }
    }
}

// 主函数
int main() {
    Graph g;
    loadUsers(g, "users.txt"); //加载文件 
    menu(g);
    return 0;
}

