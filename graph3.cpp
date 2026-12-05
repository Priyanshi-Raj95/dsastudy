#include<iostream>
#include<vector>
#include<list>
#include<queue>
#include<stack>
using namespace std;

class Graph{
public:
    int V;
    list<int> *l;
    bool isUndir;
    Graph(int V, bool isUndir=true){
        this->V= V;
        l= new list<int> [V];
        this->isUndir= isUndir;
    }
    void addEdge( int u, int v){
        l[u].push_back(v);
        if(isUndir){
            l[v].push_back(u);
        }
    }
    void topoHelper(int src, vector<bool>&vis,stack<int>&s){
        vis[src]=true;
        list<int>neighbors=l[src];
        for(int v: neighbors){
            if(!vis[v]){
                topoHelper(v,vis,s);
            }
        }
        s.push(src);
    }
    void topoSort(){
        vector<bool>vis(V,false);
        stack<int>s;
        for(int i=0;i<V;i++){
            if(!vis[i]){
                topoHelper(i,vis,s);
            }
        }
        while(s.size()>0){
            cout<<s.top()<<" ";
            s.pop();
        }
        cout<<endl;
    }
    // Kahn's algorithm
    void calInDeg(vector<int> &indeg){
        for(int i=0;i<V;i++){
            list<int>neighbors=l[i];
            for(int v:neighbors){
                indeg[v]++;
                
            }
        }
    }
    void topoSort2(){
        vector<int>indeg(V,0);
        calInDeg(indeg);
        queue<int>q;
        for(int i=0;i<V;i++){
            if(indeg[i]==0){
               q.push(i);
            }
            
        }
        while(q.size()>0){
            int curr=q.front();
            q.pop();
            cout<<curr<<" ";
            list<int>neighbors=l[curr];
            for(int x:neighbors){
                indeg[x]--;
                if(indeg[x]==0){ //no pending dependencies
                    q.push(x);
                }
            }
        }
        cout<<endl;
    }
};
int main(){
    Graph graph(6,false);
    
    graph.addEdge(2,3);
    graph.addEdge(3,1);
    graph.addEdge(4,0);
    graph.addEdge(4,1);
    graph.addEdge(5,0);
    graph.addEdge(5,2);
     
    cout<<"Topological Sorting: ";
    graph.topoSort();
    cout<<"Topological sort for Kahn's algorithm: ";
    graph.topoSort2();
    return 0;
}