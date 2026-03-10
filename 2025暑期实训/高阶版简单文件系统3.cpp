//环境：C++11
 
#include <bits/stdc++.h>
#define FILE_NODE 0 // 表示文件
#define DIR_NODE 1  // 表示目录
using namespace std;

// 结点结构
struct Node {
    string name;             // 名称
    int type;                // 类型：文件 or 目录
    string content;          // 文件内容
    Node* parent;            // 父节点
    Node* firstChild;        // 第一个孩子节点
    Node* nextSibling;       // 下一个兄弟节点
    Node(string n, int t, Node* p = nullptr) { // 构造函数
        name = n;
        type = t;
        parent = p;
        firstChild = nullptr;
        nextSibling = nullptr;
        content = "";
    }
};
// 使用哈希表提升目录查找效率：每个目录节点有一个 map<文件名, 节点指针>
unordered_map<Node*, unordered_map<string, Node*>> hash_table;
// 初始化根目录和当前目录指针
Node* root = new Node("root", DIR_NODE);
Node* current = root;
Node* openedFile = nullptr;

// 在当前目录查找名称为 name、类型为 type 的子节点，使用哈希表查找 O(1)
Node* findNode(Node* dir, string name, int type) {
    if (hash_table[dir].count(name)) {
        Node* target = hash_table[dir][name];
        if (target->type == type) return target;
    }
    return nullptr;
}

// 创建文件，插入到当前目录的链表头部（从新到旧）
void create_file(string filename) {
    if (findNode(current, filename, FILE_NODE)) {
        cout << "ERROR: file " << filename << " already exists" << endl;
        return;
    }
    Node* file = new Node(filename, FILE_NODE, current);
    file->nextSibling = current->firstChild;
    current->firstChild = file;
    hash_table[current][filename] = file; // 哈希表加速查找
    cout << "SUCCESS: created file " << filename << endl;
}

// 创建目录，结构和创建文件相似
void create_dir(string dirname) {
    if (findNode(current, dirname, DIR_NODE)) {
        cout << "ERROR: directory " << dirname << " already exists" << endl;
        return;
    }
    Node* dir = new Node(dirname, DIR_NODE, current);
    dir->nextSibling = current->firstChild;
    current->firstChild = dir;
    hash_table[current][dirname] = dir;
    cout << "SUCCESS: created directory " << dirname << endl;
}

// 删除当前目录下的指定文件，链表中移除 + 哈希表移除
void delete_file(string filename) {
    Node* prev = nullptr;
    Node* child = current->firstChild;
    while (child) {
        if (child->name == filename && child->type == FILE_NODE) {
            if (prev) prev->nextSibling = child->nextSibling;
            else current->firstChild = child->nextSibling;
            hash_table[current].erase(filename);
            delete child;
            cout << "SUCCESS: " << filename << " deleted" << endl;
            return;
        }
        prev = child;
        child = child->nextSibling;
    }
    cout << "ERROR: file not found" << endl;
}

// 递归删除目录下所有节点，后序删除
void delete_all(Node* node) {
    Node* child = node->firstChild;
    while (child) {
        Node* next = child->nextSibling;
        if (child->type == DIR_NODE) delete_all(child); // 递归删除子目录
        hash_table[node].erase(child->name);
        delete child;
        child = next;
    }
}

// 删除目录及其内容
void delete_dir(string dirname) {
    Node* prev = nullptr;
    Node* child = current->firstChild;
    while (child) {
        if (child->name == dirname && child->type == DIR_NODE) {
            if (prev) prev->nextSibling = child->nextSibling;
            else current->firstChild = child->nextSibling;
            delete_all(child);
            hash_table[current].erase(dirname);
            delete child;
            cout << "SUCCESS: " << dirname << " deleted" << endl;
            return;
        }
        prev = child;
        child = child->nextSibling;
    }
    cout << "ERROR: dir not found" << endl;
}

// 切换目录，支持 cd .. 返回上级目录
void cd(string dirname) {
    if (dirname == "..") {
        if (current->parent) current = current->parent;
        return;
    }
    Node* target = findNode(current, dirname, DIR_NODE);
    if (target) current = target;
    else cout << "ERROR: dir not found" << endl;
}

// 打开文件
void open(string filename) {
    Node* f = findNode(current, filename, FILE_NODE);
    if (!f) {
        cout << "ERROR: " << filename << " not found" << endl;
        return;
    }
    openedFile = f;
    cout << "SUCCESS: opened " << filename << endl;
}

// 写入文件内容
void write_file(string content) {
    if (!openedFile) {
        cout << "ERROR: invalid operation" << endl;
        return;
    }
    // 去除开头结尾引号
    if (content.front() == '"' && content.back() == '"') {
        content = content.substr(1, content.length() - 2);
    }
    openedFile->content += content;
    cout << "SUCCESS: successfully written" << endl;
}

// 关闭文件
void close_file() {
    if (openedFile) {
        cout << "SUCCESS: closed " << openedFile->name << endl;
        openedFile = nullptr;
    }
}

// 读取文件内容
void read_file(string filename) {
    Node* f = findNode(current, filename, FILE_NODE);
    if (!f) {
        cout << "ERROR: " << filename << " not found" << endl;
        return;
    }
    cout << "CONTENT: " << f->content << endl;
}

// 输出当前目录下所有文件和目录，文件优先，按创建顺序（从新到旧）
void ls() {
    Node* child = current->firstChild;
    while (child) {
        if (child->type == FILE_NODE)
            cout << "File " << child->name << endl;
        child = child->nextSibling;
    }
    child = current->firstChild;
    while (child) {
        if (child->type == DIR_NODE)
            cout << "Dir  " << child->name << endl;
        child = child->nextSibling;
    }
}

// 获取当前路径前缀，用于递归构造路径
string getPath(Node* node) {
    if (!node->parent || node == root) return "";
    return getPath(node->parent) + node->name + "/";
}

// 先序遍历所有文件和目录，构造路径输出
void ll_pre(Node* node, string pathPrefix) {
    Node* child = node->firstChild;
    while (child) {
        string fullPath = pathPrefix + child->name;
        if (child->type == FILE_NODE)
            cout << "File " << fullPath << endl;
        else {
            cout << "Dir  " << fullPath << endl;
            ll_pre(child, fullPath + "/");
        }
        child = child->nextSibling;
    }
}

// 后序遍历所有文件和目录，构造路径输出
void ll_post(Node* node, string pathPrefix) {
    Node* child = node->firstChild;
    while (child) {
        string fullPath = pathPrefix + child->name;
        if (child->type == DIR_NODE)
            ll_post(child, fullPath + "/");
        if (child->type == FILE_NODE)
            cout << "File " << fullPath << endl;
        else
            cout << "Dir  " << fullPath << endl;
        child = child->nextSibling;
    }
}

// 重命名文件
void rename_file(string oldname, string newname) {
    Node* file = findNode(current, oldname, FILE_NODE);
    if (!file) {
        cout << "ERROR: " << oldname << " not found" << endl;
    } else if (findNode(current, newname, FILE_NODE)) {
        cout << "ERROR: file " << newname << " already exists" << endl;
    } else {
        hash_table[current].erase(oldname);
        file->name = newname;
        hash_table[current][newname] = file;
        cout << "SUCCESS: renamed file " << oldname << " " << newname << endl;
    }
}

// 重命名目录
void rename_dir(string oldname, string newname) {
    Node* dir = findNode(current, oldname, DIR_NODE);
    if (!dir) {
        cout << "ERROR: " << oldname << " not found" << endl;
    } else if (findNode(current, newname, DIR_NODE)) {
        cout << "ERROR: dir " << newname << " already exists" << endl;
    } else {
        hash_table[current].erase(oldname);
        dir->name = newname;
        hash_table[current][newname] = dir;
        cout << "SUCCESS: renamed dir " << oldname << " " << newname << endl;
    }
}

// 在当前目录下查找所有包含 filename 的文件，使用先序遍历
void find_file_recursive(Node* node, string filename, string path, vector<string>& results) {
    Node* child = node->firstChild;
    while (child) {
        string fullPath = path + child->name;
        if (child->type == FILE_NODE && child->name.find(filename) != string::npos)
            results.push_back(fullPath);
        else if (child->type == DIR_NODE)
            find_file_recursive(child, filename, fullPath + "/", results);
        child = child->nextSibling;
    }
}

// find_file 指令
void find_file(string filename) {
    vector<string> results;
    find_file_recursive(current, filename, getPath(current), results);
    if (results.empty()) {
        cout << "ERROR: " << filename << " not found" << endl;
    } else {
        cout << "SEARCH RESULTS:" << endl;
        for (auto& path : results) cout << path << endl;
    }
}

// 命令解释与分发
void run_command(string line) {
    cout << ">> " << line << endl;
    string cmd, arg1, arg2;
    istringstream iss(line);
    iss >> cmd >> arg1 >> arg2;
    if (cmd == "create_file") create_file(arg1);
    else if (cmd == "create_dir") create_dir(arg1);
    else if (cmd == "delete_file") delete_file(arg1);
    else if (cmd == "delete_dir") delete_dir(arg1);
    else if (cmd == "cd") cd(arg1);
    else if (cmd == "ls") ls();
    else if (cmd == "ll_pre") ll_pre(current, getPath(current));
    else if (cmd == "ll_post") ll_post(current, getPath(current));
    else if (cmd == "open") open(arg1);
    else if (cmd == "write_file") write_file(line.substr(line.find(arg1)));
    else if (cmd == "close_file") close_file();
    else if (cmd == "read_file") read_file(arg1);
    else if (cmd == "rename_file") rename_file(arg1, arg2);
    else if (cmd == "rename_dir") rename_dir(arg1, arg2);
    else if (cmd == "find_file") find_file(arg1);
    else if (openedFile) cout << "ERROR: invalid operation" << endl;
}

// 主函数
int main() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty()) run_command(line);
    }
    return 0;
}

