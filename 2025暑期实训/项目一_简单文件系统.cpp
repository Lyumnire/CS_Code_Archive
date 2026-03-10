#include<bits/stdc++.h>
#define FILE_NODE 0 //表示文件 
#define DIR_NODE 1 //表示目录 
using namespace std ;

struct Node { //结点结构 
	string name ;
	int type ; //类型，0表文件，1表目录 
	string content ;
	Node* parent ; //父节点 
	Node* firstChild ; //第一个孩子 
	Node* nextSibling ; //下一个兄弟节点 
	Node(string n ,int t , Node* p = nullptr){//创建新节点 
		name = n ;
		type = t ;
		parent = p ;
		firstChild = nullptr ;
		nextSibling = nullptr ;
		content = "" ;
	}
};
Node* root = new Node("root",DIR_NODE) ; //根目录 
Node* current = root ; //当前目录 
Node* openedFile = nullptr ; //当前打开的文件 

Node* findNode(Node* dir , string name , int type){ //在当前目录下查找节点 （当前目录，查找名称，查找类型） 
	Node* child = dir->firstChild ; 
	while(child){
		if(child->name == name && child->type == type) return child ;//找到名称和类型军匹配，返回 
		child = child->nextSibling ; //找同一目录下的兄弟节点 
	}
	return nullptr;

}

void create_file(string filename){ //创建文件 
	if(findNode(current , filename,FILE_NODE)){ //找到文件，说明文件已存在 
		cout << "ERROR: file" << filename << "already exists" << endl ;
		return ;
	}
	Node* file = new Node(filename,FILE_NODE,current) ; //创建 
	file->nextSibling = current->firstChild ; //上一个文件变为此文件的下一个兄弟节点 
	current->firstChild = file ; //此文件变为第一个孩子 
	cout << "SUCCESS: created file " << filename << endl ;
} 
void create_dir(string dirname){//创建目录 
	if(findNode(current,dirname,DIR_NODE)){ 
		cout << "ERROR:directory" << dirname << " already exists" << endl ;
		return ;
		
	}
	Node* dir = new Node(dirname , DIR_NODE,current) ;
	dir->nextSibling = current->firstChild ;
	current->firstChild = dir ;
	cout << "SUCCESS: created dirctory" << dirname << endl ;
}

void cd(string dirname){ //切换目录 
	if(dirname == ".."){//返回上一级 
		if(current->parent != nullptr) current = current->parent ;
		return ;
	}
	Node* target = findNode(current,dirname,DIR_NODE) ; //查找子目录 ;
	if(target) current = target ; //找到，更新当前目录 
	else cout << "ERROR: dir not found" << endl ;
	
}

void open(string filename){ //打开文件 
	Node* f = findNode(current,filename,FILE_NODE) ;//在当前目录查找此文件 
	if(!f){
		cout << "ERROR: "<< filename << " not found" << endl ;
		return ;
	} 
	
	openedFile = f ; //打开 
	cout << "SUCCESS: opened " << filename<< endl ;
	
}

void write_file(string content){ //写入内容 
	if(!openedFile){ //不存在打开的文件 
		cout<< "ERROR: invalid operation" << endl ;
		return ;
	}
	openedFile->content += content ; //写入 
	cout << "SUCCESS: successfully written" << endl ;
	
}
void close_file(){ //关闭文件 
	if(openedFile){ //存在打开的文件 
		cout << "SUCCESS: closed " << openedFile->name << endl ;
		openedFile = nullptr ; //赋空值，关闭文件 
		
	}
}

void read_file(string filename){//读取内容 
	Node* f = findNode(current,filename,FILE_NODE) ;
	if(!f){ //不存在 
		cout << "ERROR: " << filename<<" not found"<<endl ;
		return ;
		
	}
	cout<< "CONTENT: " << f->content << endl ; //输出内容 
	
}


void ls(){//输出当前目录下的文件和目录 
	Node* child = current->firstChild ; //从当前目录下的第一个孩子开始遍历 
	Node* temp = child ;
	while(temp){ //先输出文件 
		if(temp->type == FILE_NODE) cout << "File" << temp->name << endl ;
		temp = temp->nextSibling ; //传给兄弟节点 
		
	} 
	
	temp = child ;
	while(temp){ //输出目录 
		if(temp->type == DIR_NODE) cout << "Dir " << temp->name << endl ;
		temp = temp->nextSibling ;
		
	} 
}

string getPath(Node* node){ //获取路径前缀 
	if(!node->parent || node == root) return "" ;
	return getPath(node->parent) + node->name + "/" ; //往上一级递归 
}

void ll_pre(Node* node , string pathPrefix){ //递归先序遍历所有目录及其包含的文件，并输出对应文件的路径 
	Node* child = node->firstChild ;
	while(child){
		string fullPath = pathPrefix +child->name ;
		if(child->type == FILE_NODE) cout << "File "<< fullPath << endl ;
		else {
			cout << "Dir " << fullPath << endl ;
			ll_pre(child,fullPath + '/') ; //递归遍历子目录 
		}
		
		child = child->nextSibling ;	
	}
	
}
void rename_file(string oldname,string newname) {//重命名文件 
	Node* file = findNode(current , oldname, FILE_NODE) ;
	if(!file){//文件不存在 
		cout << "ERROR: " << oldname << " not found" << endl ;
		
	}else if(findNode(current , newname , FILE_NODE)){ //命名重复 
		cout << "ERROR: file " << newname << " already exists" << endl ;
		
	}else{ //修改成功 
		file->name = newname ;
		cout << "SUCCESS: renamed dir " << oldname << " " << newname << endl ;
		
	}
} 
void rename_dir(string oldname , string newname) {//重命名目录，同上 
    Node* dir = findNode(current , oldname , DIR_NODE) ;
    if(!dir){
        cout << "ERROR: " << oldname << " not found" << endl ;
        
    }else if(findNode(current , newname , DIR_NODE)){
        cout << "ERROR: dir" <<oldname<< "already exists"<< endl ;
        
    }else{
        dir->name = newname ;
        cout << "SUCCESS: renamed dir" << oldname<<" " << newname << endl ;
        
    }
}

void run_command(string line){ //处理输入的命令
    cout << ">> " << line << endl ; //显示命令 
    string cmd , arg1 , arg2 ;
    istringstream iss(line) ; //字符串输入流 
    iss >> cmd>> arg1 >> arg2 ; //依次提取line中的单词 
    if(cmd == "create_file") create_file(arg1) ;
    else if(cmd == "create_dir") create_dir(arg1) ;
    else if(cmd == "cd") cd(arg1) ;
    else if(cmd == "ls") ls() ;
    else if(cmd == "ll_pre") ll_pre(current , getPath(current)) ;
    else if(cmd == "open") open(arg1) ;
    else if(cmd == "write_file") write_file(arg1) ;
    else if(cmd == "close_file") close_file() ;
    else if(cmd == "read_file") read_file(arg1) ;
    else if(cmd == "rename_file") rename_file(arg1,arg2) ;
    else if(cmd == "rename_dir") rename_dir(arg1,arg2) ;
    else if(openedFile) cout << "ERROR: invalid operation" << endl ;
}
signed main(){
    
    string line ;
    
    while(getline(cin,line)){ //输入指令 
        if(!line.empty()){
            run_command(line) ; //运行指令 
            
        }
    }
    
    return 0 ;    
} 

