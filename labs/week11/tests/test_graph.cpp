#include "graph.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>
#include <iostream>
template<class G> void exercise(bool directed) {
    G g(4,directed);
    assert(g.vertex_count()==4 && g.edge_count()==0);
    assert(g.neighbors(3).empty());
    assert(g.add_edge(0,1));
    assert(!g.add_edge(0,1));
    assert(g.edge_count()==1);
    assert(g.has_edge(0,1));
    assert(g.has_edge(1,0)==!directed);
    assert(g.add_edge(0,3));
    assert((g.neighbors(0)==std::vector<std::size_t>{1,3}));
    assert(g.add_edge(2,2));
    assert(g.edge_count()==3 && g.has_edge(2,2));
    assert(g.remove_edge(2,2));
    assert(!g.remove_edge(2,2));
    assert(g.edge_count()==2);
    assert(g.remove_edge(0,1));
    assert(!g.has_edge(0,1));
    if(!directed) assert(!g.has_edge(1,0));
    assert(g.edge_count()==1);
    bool thrown=false;
    try { g.add_edge(4,0); } catch(const std::out_of_range&) { thrown=true; }
    assert(thrown);
}
template<class G> void directed_cycle() {
    G g(3,true);
    assert(g.add_edge(0,1) && g.add_edge(1,2) && g.add_edge(2,0));
    assert(g.edge_count()==3);
    for (std::size_t u=0; u<3; ++u) {
        std::size_t v=(u+1)%3;
        assert(g.has_edge(u,v));
        assert(!g.has_edge(v,u));
        assert((g.neighbors(u)==std::vector<std::size_t>{v}));
    }
    assert(g.add_edge(1,0));
    assert(g.edge_count()==4);
    assert((g.neighbors(1)==std::vector<std::size_t>{0,2}));
    assert(g.remove_edge(2,0));
    assert(!g.has_edge(2,0) && g.has_edge(0,1));
    assert(g.edge_count()==3);
}
template<class G> void undirected_self_loop() {
    G g(3,false);
    assert(g.add_edge(1,1));
    assert(!g.add_edge(1,1));
    assert(g.edge_count()==1);
    assert((g.neighbors(1)==std::vector<std::size_t>{1}));
    assert(g.add_edge(1,0));
    assert(g.edge_count()==2);
    assert((g.neighbors(1)==std::vector<std::size_t>{0,1}));
    assert((g.neighbors(0)==std::vector<std::size_t>{1}));
    assert(g.remove_edge(1,1));
    assert(g.edge_count()==1);
    assert(!g.has_edge(1,1) && g.has_edge(0,1) && g.has_edge(1,0));
    assert((g.neighbors(1)==std::vector<std::size_t>{0}));
}
int main() {
    exercise<AdjacencyMatrixGraph>(true);
    exercise<AdjacencyMatrixGraph>(false);
    exercise<AdjacencyListGraph>(true);
    exercise<AdjacencyListGraph>(false);
    directed_cycle<AdjacencyMatrixGraph>();
    directed_cycle<AdjacencyListGraph>();
    undirected_self_loop<AdjacencyMatrixGraph>();
    undirected_self_loop<AdjacencyListGraph>();
    std::cout << "Week 11 graph tests passed\n";
}
