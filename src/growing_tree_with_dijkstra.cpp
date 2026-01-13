#include <bits/stdc++.h>
using namespace std;

struct Cell { bool visited=false; bool walls[4]={true,true,true,true}; };
int opposite(int d){ return (d+2)%4; }

int main(int argc, char** argv){
    if(argc < 4){
        cerr << "Usage: " << argv[0] << " <width> <height> <strategy> [seed]\n";
        return 1;
    }

    int outW = stoi(argv[1]);
    int outH = stoi(argv[2]);
    string strat = argv[3];
    uint32_t seed = (argc >= 5) ? (uint32_t)stoul(argv[4]) : (uint32_t)chrono::high_resolution_clock::now().time_since_epoch().count();
    mt19937 rng(seed);

    int cellW = outW/2, cellH = outH/2;
    vector<Cell> grid(cellW*cellH);

    auto idx = [&](int x,int y){return y*cellW+x;};
    auto in_bounds=[&](int x,int y){return x>=0&&x<cellW&&y>=0&&y<cellH;};

    const int dx[4]={0,1,0,-1}, dy[4]={-1,0,1,0};
    deque<pair<int,int>> active;

    uniform_int_distribution<int> distX(0,cellW-1), distY(0,cellH-1);
    int sx=distX(rng), sy=distY(rng);
    grid[idx(sx,sy)].visited=true;
    active.emplace_back(sx,sy);

    auto choose_index=[&](mt19937&rng)->int{
        if(strat=="newest") return (int)active.size()-1;
        else if(strat=="oldest") return 0;
        else if(strat=="random"){
            uniform_int_distribution<int>d(0,(int)active.size()-1); return d(rng);
        } else if(strat=="mixed"){
            uniform_real_distribution<double>p(0,1);
            if(p(rng)<0.7) return (int)active.size()-1;
            uniform_int_distribution<int>d(0,(int)active.size()-1); return d(rng);
        }
        return (int)active.size()-1;
    };

    while(!active.empty()){
        int pick=choose_index(rng);
        auto [cx,cy]=active[pick];
        array<int,4> candDirs; int cand=0;
        for(int d=0;d<4;++d){
            int nx=cx+dx[d], ny=cy+dy[d];
            if(in_bounds(nx,ny) && !grid[idx(nx,ny)].visited)
                candDirs[cand++]=d;
        }
        if(cand>0){
            uniform_int_distribution<int>dd(0,cand-1);
            int dir=candDirs[dd(rng)];
            int nx=cx+dx[dir], ny=cy+dy[dir];
            grid[idx(cx,cy)].walls[dir]=false;
            grid[idx(nx,ny)].walls[opposite(dir)]=false;
            grid[idx(nx,ny)].visited=true;
            active.emplace_back(nx,ny);
        } else {
            if(pick==0) active.pop_front();
            else if(pick==(int)active.size()-1) active.pop_back();
            else active.erase(active.begin()+pick);
        }
    }

    int asciiW=cellW*2+1, asciiH=cellH*2+1;
    vector<string> maze(asciiH,string(asciiW,'#'));

    for(int y=0;y<cellH;++y){
        for(int x=0;x<cellW;++x){
            int ax=x*2+1, ay=y*2+1;
            maze[ay][ax]=' ';
            auto &c=grid[idx(x,y)];
            if(!c.walls[0]) maze[ay-1][ax]=' ';
            if(!c.walls[1]) maze[ay][ax+1]=' ';
            if(!c.walls[2]) maze[ay+1][ax]=' ';
            if(!c.walls[3]) maze[ay][ax-1]=' ';
        }
    }

    // entrances
    maze[1][0]=' ';
    maze[asciiH-2][asciiW-1]=' ';

    cout<<"Growing Tree Maze + Dijkstra pathfinding\n";
    cout<<"Seed="<<seed<<" strategy="<<strat<<"\n\n";

    // ---------------- Dijkstra ----------------
    pair<int,int> start={1,0}, goal={asciiW-2,asciiH-1};
    vector<vector<int>> dist(asciiH,vector<int>(asciiW,INT_MAX));
    vector<vector<pair<int,int>>> parent(asciiH,vector<pair<int,int>>(asciiW,{-1,-1}));
    dist[start.second][start.first]=0;

    using Node=pair<int,pair<int,int>>; // (dist,(x,y))
    priority_queue<Node,vector<Node>,greater<Node>>pq;
    pq.push({0,start});

    int dirx[4]={0,1,0,-1}, diry[4]={-1,0,1,0};

    while(!pq.empty()){
        auto [d,pos]=pq.top();pq.pop();
        int x=pos.first,y=pos.second;
        if(d!=dist[y][x]) continue;
        if(pos==goal) break;
        for(int i=0;i<4;i++){
            int nx=x+dirx[i], ny=y+diry[i];
            if(nx<0||ny<0||nx>=asciiW||ny>=asciiH) continue;
            if(maze[ny][nx]=='#') continue;
            if(dist[ny][nx]>d+1){
                dist[ny][nx]=d+1;
                parent[ny][nx]={x,y};
                pq.push({dist[ny][nx],{nx,ny}});
            }
        }
    }

    // Reconstruct path
    pair<int,int> cur=goal;
    while(cur!=make_pair(-1,-1) && cur!=start){
        auto [x,y]=cur;
        if(maze[y][x]==' ') maze[y][x]='.'; // mark path
        cur=parent[y][x];
    }
    maze[start.second][start.first]='S';
    maze[goal.second][goal.first]='E';

    for(auto &row:maze) cout<<row<<"\n";

    return 0;
}