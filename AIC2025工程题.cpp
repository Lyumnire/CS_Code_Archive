#include<bits/stdc++.h>
using namespace std;
const int N = 4010;
const int M = 910 ;
struct Task{
	double v , p , h ;
	int id ;
};
struct PC{
	double p = 0 ;
	double h = 0 ; //p, h : 实际负载 
	double mxp , mxh;
};
bool cmp(const Task& a , const Task& b){
	if(a.v != b.v)return a.v>b.v ;
	else if(a.h != b.h) return a.h<b.h;
	return a.p < b.p ;
}
int ans[N] = {0};
bool vis[N] = {false} ;
int main(){
	int n , m ;
	double k ;
	
	vector<PC> pc(M);
	cin >> n >> m >> k;
	
	vector<Task> tasks(n);
	for(int i = 0 ; i < n ; i ++){
		cin >> tasks[i].v >> tasks[i].p >> tasks[i].h ;
		tasks[i].id = i + 1 ;
	}
	
	sort(tasks.begin(),tasks.end(),cmp);
	
	for(int i = 0 ; i < m ; i ++){
		cin >> pc[i].mxp >> pc[i].mxh ;
		 
	}
	bool improvement = true;
	while(improvement){
		improvement = false ;
		for(int i = 0 ;i < m ; i ++){
				for( int j = 0 ; j < n ; j ++){
					if(vis[j] || pc[i].p + tasks[j].p > pc[i].mxp) continue ;
					double zzp = pc[i].p + tasks[j].p; //装载 
					double zzh = pc[i].h + tasks[j].h;
					if(zzh > pc[i].mxh) continue ;
					if(i != 0){ //不是头 
						if(pc[i-1].h + tasks[j].h*k > pc[i-1].mxh) continue;
					}
					if(i != m-1){ //不是尾 
						if(tasks[j].h*k + pc[i+1].h > pc[i+1].mxh )continue;
						pc[i+1].h += tasks[j].h*k ;
					}
					
					pc[i].p = zzp;
					pc[i].h = zzh;
					pc[i-1].h += tasks[j].h*k;
					ans[tasks[j].id] = i+1  ;
					vis[j] = true ;
					improvement = true ;
					//cout <<"ok";
					break;
				}
		}
	}
	for(int i = 1 ; i <= n ; i ++){
		cout << ans[i] ;
		if(i != n) cout << " ";
	}
	
	return 0;
}
