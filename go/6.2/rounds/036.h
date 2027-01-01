#pragma once
#include "api.h"
#include <cmath>
#include <cstring>
#include <istream>
#include <functional>
#include <limits>
#include <ostream>
#include <optional>

namespace learner {
using namespace go19;

struct Random {
    uint64_t state;
    explicit Random(uint64_t seed) : state(mix(seed) | 1) {}
    uint32_t draw() {
        uint64_t x = state;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        state = x;
        return uint32_t((x * 2685821657736338717ULL) >> 32);
    }
    float unit() { return (draw() >> 8) * (1.0f / 16777216.0f); }
    int index(int n) { return int((uint64_t(draw()) * uint32_t(n)) >> 32); }
};

struct Surroundings {
    uint8_t distance[3][extent]{};
    template<class B> explicit Surroundings(const B& b) {
        for (int s=1; s<=2; ++s) {
            auto& dist=distance[s];
            std::fill_n(dist,extent,uint8_t(30));
            for (int i=0; i<361; ++i) {
                int p=point(i);
                dist[p]=b.color[p]==s ? 0 : std::min(30,1+std::min(dist[p-1],dist[p-stride]));
            }
            for (int i=360; i>=0; --i) {
                int p=point(i);
                dist[p]=std::min(int(dist[p]),1+std::min(dist[p+1],dist[p+stride]));
            }
            for (int i=0; i<361; ++i) if (dist[point(i)]>10) dist[point(i)]=30;
        }
    }
};

struct Shape {
    int room = 0, friends = 0, enemies = 0, walls = 0;
    int groups = 0, opposing = 0, mass = 1, capture = 0, save = 0;
    int liberties = 0, attack = 0, pressure = 0, defend = 0;
    int diagonal = 0, enemy_diagonal = 0, weak_links = 0;
    bool eye = false;
};

template<class B> inline Shape inspect(const B& b, int p) {
    Shape a;
    int s = b.us(), seen[4], n = 0;
    Bits air{};
    for (int d : dirs) {
        int q = p+d, c = b.color[q];
        if (!c) {
            air.put(q);
            ++a.room;
            continue;
        }
        if (c == 3) { ++a.walls; continue; }
        if (c == s) ++a.friends;
        else ++a.enemies;
        int g = b.id[q];
        if (std::find(seen, seen+n, g) != seen+n) continue;
        seen[n++] = g;
        int libs = b.num[g], cnt = b.size[g];
        if (c == s) {
            ++a.groups;
            a.mass += cnt;
            air |= b.air[g];
            if (libs == 1) a.save += cnt;
            if (libs == 2) a.defend += cnt;
            if (libs <= 4) ++a.weak_links;
        } else {
            ++a.opposing;
            if (libs == 1) a.capture += cnt;
            if (libs == 2) a.attack += cnt;
            if (libs == 3) a.pressure += cnt;
        }
    }
    for (int j = 4; j < 8; ++j) {
        int c = b.color[p+ring[j]];
        a.diagonal += c == s;
        a.enemy_diagonal += c == 3-s;
    }
    air.drop(p);
    a.liberties = air.count();
    if (a.capture) {
        for (int d : dirs) {
            int q = p+d;
            if (b.color[q] == 3-s && b.num[b.id[q]] == 1) ++a.liberties;
        }
        if (a.groups && a.capture >= 2) a.liberties = std::max(2,a.liberties);
    }
    a.eye = !a.room && !a.enemies && a.enemy_diagonal < (a.walls ? 1 : 2);
    return a;
}

inline float capped_log(int v) {
    static const auto values = [] {
        std::array<float, 65> t{};
        for (int i = 0; i <= 64; ++i) t[i] = std::log1p(float(i));
        return t;
    }();
    return values[std::min(v,64)];
}

template<class B> inline float move_value_dist(const B& b, int p, const Shape& a, int own, int enemy) {
    int loc = geo.loc[p], line = loc/10, other = loc%10;
    float early = std::max(0.0f, 1.0f - b.occupied/110.0f);
    float v = 0;
    if (line == 0) v -= enemy <= 2 && own <= 2 ? 1.8f : 4.5f;
    if (line == 1) v -= 1.35f + 0.9f*early;
    if (line == 2 || line == 3) v += 0.5f + early;
    if (line >= 5) v -= 1.2f*early;
    int near = std::min(own,enemy);
    if (line >= 2 && line <= 3 && other <= 4 && near >= 5)
        v += early*(3.0f - 0.32f*std::abs(other-3) - 0.22f*std::abs(line-3));
    if (near >= 3 && line >= 2 && line <= 4)
        v += early*(near <= 6 ? 0.8f : 0.45f);
    if (enemy <= 3 && own <= 4) v += 1.2f;
    if (own == 2 && enemy <= 3) v += 0.55f;
    if (own < enemy-2 && own <= 2) v -= 2.0f;
    if (enemy < own-2 && enemy <= 2) v -= 1.25f;
    if (a.room <= 1 && !a.enemies) v -= 1.5f;
    if (a.groups == 1 && !a.save && !a.defend && a.friends >= 2) v -= 1.0f;
    if (a.friends == 1 && !a.enemies && a.diagonal == 0 && own+2 < enemy) v -= 0.75f;
    if (a.groups >= 2 && (a.enemies || a.enemy_diagonal))
        v += 1.1f + 0.4f*a.weak_links;
    if (a.opposing >= 2 && (a.friends || a.diagonal)) v += 1.35f;
    if (a.diagonal && a.room >= 2 && enemy <= 3) v += 0.50f;
    if (!a.groups && a.enemies >= 2 && a.room <= 2 && !a.capture) v -= 1.6f;
    if (a.enemies && a.groups && a.room >= 2) v += 0.40f;
    if (a.eye && !a.save) v -= 13.0f;
    if (a.liberties <= 1 && !a.capture) v -= 6.5f + capped_log(a.mass);
    else if (a.liberties == 2 && !a.capture && a.room <= 1) v -= 0.85f;
    if (a.capture) v += 3.9f + 1.4f*capped_log(a.capture) + (a.save ? 1.2f : 0.0f);
    if (a.save && a.liberties >= 2)
        v += 2.6f + 1.55f*capped_log(a.save) + (a.liberties > 2 ? 1.2f : -0.7f);
    if (a.attack && a.liberties > 1)
        v += 1.35f + 0.73f*capped_log(a.attack) + 0.40f*(a.opposing > 1);
    if (a.defend && a.liberties >= 3) v += 0.9f + 0.53f*capped_log(a.defend);
    if (a.pressure && a.liberties >= 2) v += 0.32f + 0.28f*capped_log(a.pressure);
    if (b.last && near <= 3) {
        int r = geo.dist[b.last][p];
        v += r <= 3 ? 0.65f : (r <= 6 ? 0.32f : 0.0f);
    }
    return v;
}


template<class B> inline float move_value(const B& b, const Surroundings& env, int p, const Shape& a) {
    int s=b.us();
    return move_value_dist(b,p,a,env.distance[s][p],env.distance[3-s][p]);
}

struct Pattern {
    uint8_t empty = 0, ours = 0, theirs = 0, eye = 0, reply = 0, diagonals = 0;
};
struct Patterns {
    Pattern table[2][65536]{};
    Patterns() {
        for (int s = 1; s <= 2; ++s) for (int code = 0; code < 65536; ++code) {
            int v[8];
            for (int k = 0; k < 8; ++k) v[k] = (code >> (2*k)) & 3;
            auto& t = table[s-1][code];
            int walls = 0, ed = 0, od = 0;
            for (int k = 0; k < 4; ++k) {
                t.empty += v[k] == 0;
                t.ours += v[k] == s;
                t.theirs += v[k] == 3-s;
                walls += v[k] == 3;
                ed += v[4+k] == 3-s;
                od += v[4+k] == s;
            }
            t.diagonals = od;
            t.eye = !t.empty && !t.theirs && ed < (walls ? 1 : 2);
            int weight = 0;
            for (int k = 0; k < 4; ++k) {
                int a = v[k], b = v[(k+1)%4], c = v[k+4];
                if (a == 3-s && b == 3-s && c != 3-s && (t.ours || od))
                    weight += 28;
                if (a == s && b == s && c == 3-s) weight += 32;
                if (((a == 0 && b == 3-s) || (a == 3-s && b == 0)) && c == s)
                    weight += 22;
                if (((a == s && b == 3-s) || (a == 3-s && b == s)) && c != s)
                    weight += 20;
                if (((a == 0 && b == s) || (a == s && b == 0)) && c == 3-s)
                    weight += 17;
            }
            if (t.ours && t.theirs && t.empty >= 1) weight += 14;
            if (walls && t.ours && t.theirs) weight += 18;
            if (t.theirs >= 2 && !t.ours && t.empty <= 1) weight /= 4;
            if (!t.empty && !t.theirs) weight = 0;
            t.reply = std::min(120,weight);
        }
    }
};
inline const Patterns patterns;

struct SimBoard {
    uint8_t color[extent];
    uint16_t id[extent], next[extent], size[extent], num[extent];
    Bits air[extent];
    uint64_t keys[extent], hash;
    uint16_t head[2048], pattern[extent]{}, empty[361]{}, slot[extent]{};
    Position position;
    int ply, last, prev, passes, occupied, vital_reply = 0;
    explicit SimBoard(const Board& b)
        : hash(b.hash), position(b.position), ply(b.ply), last(b.last),
          prev(b.prev), passes(b.passes), occupied(b.occupied) {
        std::memcpy(color,b.color,sizeof color);
        std::memcpy(id,b.id,sizeof id);
        std::memcpy(next,b.next,sizeof next);
        std::memcpy(size,b.size,sizeof size);
        std::memcpy(num,b.num,sizeof num);
        std::memcpy(air,b.air,sizeof air);
        std::memcpy(keys,b.keys,sizeof keys);
        std::memcpy(head,b.head,sizeof head);
        int n = 0;
        for (int i = 0; i < 361; ++i) {
            int p = point(i);
            uint16_t code = 0;
            for (int j = 0; j < 8; ++j) code |= uint16_t(color[p+ring[j]] << (2*j));
            pattern[p] = code;
            if (!color[p]) { slot[p] = n; empty[n++] = p; }
        }
    }
    int us() const { return side(ply); }
    const Pattern& shape(int p) const { return patterns.table[us()-1][pattern[p]]; }
    void flip(int p, int c) {
        for (int j = 0; j < 8; ++j) pattern[p-ring[j]] ^= uint16_t(c << (2*j));
    }
    int liberty(int g) const {
        for (int i = 0; i < 8; ++i) if (air[g].w[i])
            return 64*i + __builtin_ctzll(air[g].w[i]);
        return 0;
    }
    bool permissible(int p, const History& h) const {
        int s = us();
        uint64_t v = hash ^ geo.zobrist[s][p];
        int captured[4], n = 0;
        bool alive = shape(p).empty > 0;
        for (int d : dirs) {
            int q = p+d, c = color[q], g = id[q];
            if (c == s) alive |= num[g] > 1;
            else if (c == 3-s && num[g] == 1) {
                alive = true;
                if (std::find(captured,captured+n,g) == captured+n) {
                    v ^= keys[g];
                    captured[n++] = g;
                }
            }
        }
        if (!alive) return false;
        for (int j = head[v & 2047]; j; j = h[j].link) {
            if (h[j].hash != v) continue;
            Position after = position;
            after[s-1].put(p);
            for (int k = 0; k < n; ++k) {
                int g = captured[k], q = g;
                do { after[2-s].drop(q); q = next[q]; } while (q != g);
            }
            if (after == h[j].position) return false;
        }
        return true;
    }
    bool sensible(int p, const History& h) const {
        if (color[p]) return false;
        const Pattern& pat = shape(p);
        if (pat.eye) return false;
        if (pat.empty >= 2 && !pat.theirs) {
            uint64_t v = hash ^ geo.zobrist[us()][p];
            return !head[v & 2047] || permissible(p,h);
        }
        if (pat.empty < 2) {
            int s = us();
            bool healthy = false;
            for (int d : dirs) {
                int q = p+d, g = id[q];
                if (color[q] == s) healthy |= num[g] > 2;
                else if (color[q] == 3-s) healthy |= num[g] == 1;
            }
            if (!healthy) {
                if (!pat.ours || (pat.ours == 1 && pat.empty == 0)) return false;
                Bits other{};
                for (int d : dirs) if (color[p+d] == s) other |= air[id[p+d]];
                other.drop(p);
                for (int d : dirs) if (!color[p+d]) other.put(p+d);
                if (other.count() < 2) return false;
            }
        }
        return permissible(p,h);
    }
    void add_air(int g, int p) {
        if (!air[g].has(p)) { air[g].put(p); ++num[g]; }
    }
    void join(int root, int g) {
        int q = g;
        do { id[q] = root; q = next[q]; } while (q != g);
        std::swap(next[root],next[g]);
        air[root] |= air[g];
        num[root] = air[root].count();
        size[root] += size[g];
        keys[root] ^= keys[g];
    }
    void play(int p, History& h) {
        int s = us();
        vital_reply = 0;
        prev = last;
        last = p;
        ++ply;
        if (!p) { ++passes; return; }
        passes = 0;
        int ne = 361-occupied;
        int swap = empty[ne-1];
        empty[slot[p]] = swap;
        slot[swap] = slot[p];
        ++occupied;
        int roots[4], n = 0, dead[4], m = 0, root = p;
        size[p] = 1;
        for (int d : dirs) {
            int q = p+d, g = id[q];
            if (!g || !air[g].has(p)) continue;
            air[g].drop(p);
            --num[g];
            if (color[q] == s) {
                roots[n++] = g;
                if (size[g] >= size[root]) root = g;
            } else if (!num[g]) dead[m++] = g;
        }
        position[s-1].put(p);
        uint64_t key = geo.zobrist[s][p];
        hash ^= key;
        color[p] = s;
        id[p] = root;
        flip(p,s);
        if (root == p) {
            next[p] = p;
            air[p] = {};
            num[p] = 0;
            keys[p] = 0;
        } else {
            next[p] = next[root];
            next[root] = p;
            ++size[root];
        }
        keys[root] ^= key;
        for (int k = 0; k < n; ++k) if (roots[k] != root) join(root,roots[k]);
        for (int d : dirs) if (!color[p+d]) add_air(root,p+d);
        for (int k = 0; k < m; ++k) {
            int g = dead[k], q = g;
            hash ^= keys[g];
            do {
                slot[q] = 361-occupied;
                empty[361-occupied] = q;
                --occupied;
                color[q] = id[q] = 0;
                flip(q,3-s);
                position[2-s].drop(q);
                for (int d : dirs)
                    if (color[q+d] == s) add_air(id[q+d],q);
                q = next[q];
            } while (q != g);
            if (size[g]>=3 && size[g]<=6) {
                int top_degree=0, center=0, graph_edges=0;
                bool sealed=true;
                do {
                    int degree=0;
                    for (int d : dirs) {
                        int r=q+d;
                        if (!color[r]) {
                            if (slot[r]<ne-1 || slot[r]>=361-occupied) sealed=false;
                            ++degree;
                        }
                    }
                    graph_edges += degree;
                    if (degree>top_degree) { top_degree=degree; center=q; }
                    q=next[q];
                } while(q!=g);
                bool vital=(size[g]==3 && top_degree==2) ||
                    (size[g]==4 && (top_degree>=3 || graph_edges==8)) ||
                    (size[g]==5 && (top_degree>=4 || (top_degree>=3 && graph_edges>=10))) ||
                    (size[g]==6 && top_degree>=3 && graph_edges>=14);
                if (sealed && vital) vital_reply=center;
            }
        }
        auto& top = head[hash & 2047];
        h[ply] = {position, hash, top};
        top = ply;
    }
    int area(uint8_t* colors = nullptr) const {
        if (colors) std::memcpy(colors,color,sizeof color);
        int score = position[0].count()-position[1].count();
        Bits seen{};
        int queue[361];
        for (int i = 0; i < 361-occupied; ++i) {
            int p = empty[i];
            if (seen.has(p)) continue;
            int n = 1, owners = 0;
            queue[0] = p;
            seen.put(p);
            for (int k = 0; k < n; ++k) for (int d : dirs) {
                int q = queue[k]+d, c = color[q];
                if (c == 3) continue;
                if (c) owners |= c;
                else if (!seen.has(q)) { seen.put(q); queue[n++] = q; }
            }
            if (colors && (owners==1 || owners==2))
                for (int k=0; k<n; ++k) colors[queue[k]] = uint8_t(owners);
            if (owners == 1) score += n;
            if (owners == 2) score -= n;
        }
        return score;
    }
};

struct Edges {
    uint16_t neighbour[extent][4]{};
    Edges() {
        for (int i=0;i<361;++i) {
            int p=point(i);
            for (int k=0;k<4;++k) neighbour[p][k]=geo.all.has(p+dirs[k]) ? p+dirs[k] : p;
        }
    }
};
inline const Edges grid_edges;

struct Zones {
    uint16_t region[extent]{}, army[extent]{}, eyes[extent]{};
    uint8_t owned[extent]{}, degree[extent]{}, vital[extent]{};
    uint16_t space[extent]{}, stones[extent]{}, air[extent]{};
    float field[2][extent]{};
    int group(int g) {
        while (army[g] != g) { army[g] = army[army[g]]; g = army[g]; }
        return g;
    }
    void connect(int a, int b) {
        a = group(a); b = group(b);
        if (a != b) army[b] = a;
    }
    explicit Zones(const SimBoard& b) {
        for (int i = 0; i < extent; ++i) army[i] = i;
        for (int i = 0; i < 361; ++i) {
            int p = point(i), c = b.color[p];
            if (!c) continue;
            for (int k = 0; k < 2; ++k) {
                int q = p+ring[k+4];
                if (b.color[q] == c && b.id[q] != b.id[p] &&
                    b.color[p+dirs[k]]==0 && b.color[p+dirs[k+1]]==0)
                    connect(b.id[p],b.id[q]);
            }
        }
        int queue[361];
        for (int i = 0; i < 361; ++i) {
            int p = point(i);
            if (b.color[p]) {
                int g = group(b.id[p]);
                ++stones[g];
                if (b.id[p]==p) air[g] += b.num[p];
                continue;
            }
            if (region[p]) continue;
            int n = 1, owners = 0, army_id = -1, max_degree = 0, graph_edges = 0;
            queue[0] = p;
            region[p] = p;
            for (int k = 0; k < n; ++k) {
                int q = queue[k], deg = 0;
                for (int d : dirs) {
                    int r = q+d, c = b.color[r];
                    if (c==3) continue;
                    if (c) {
                        owners |= c;
                        int g = group(b.id[r]);
                        if (army_id==-1) army_id = g;
                        else if (army_id!=g) army_id=0;
                    } else {
                        ++deg;
                        if (!region[r]) { region[r] = p; queue[n++] = r; }
                    }
                }
                degree[q] = deg;
                graph_edges += deg;
                max_degree = std::max(max_degree,deg);
            }
            space[p] = n;
            if (owners==1 || owners==2) {
                owned[p] = owners;
                if (army_id>0 && n<=16) ++eyes[army_id];
                if (n>=3 && n<=6) for (int k = 0; k < n; ++k) {
                    int q = queue[k];
                    if (degree[q]!=max_degree) continue;
                    bool kill = (n==3 && max_degree==2) ||
                                (n==4 && (max_degree>=3 || graph_edges==8)) ||
                                (n==5 && (max_degree>=4 || (max_degree>=3 && graph_edges>=10))) ||
                                (n==6 && max_degree>=3 && graph_edges>=14);
                    if (kill) vital[q] = 1;
                }
            }
        }
        // Diffuse stone strength a short distance to estimate support on either side of a move.
        for (int s = 1; s <= 2; ++s) {
            auto& influence = field[s-1];
            float temp[extent]{};
            for (int i = 0; i < 361; ++i) {
                int p=point(i);
                if (b.color[p] == s) {
                    int g = group(b.id[p]);
                    influence[p] = eyes[g]>=2 ? 1.22f : (air[g]<=2 ? 0.57f : 1.0f);
                }
            }
            for (int k = 0; k < 4; ++k) {
                for (int i = 0; i < 361-b.occupied; ++i) {
                    int p = b.empty[i];
                    const auto& q=grid_edges.neighbour[p];
                    temp[p]=0.228f*(influence[q[0]]+influence[q[1]]+influence[q[2]]+influence[q[3]]);
                }
                for (int i = 0; i < 361-b.occupied; ++i) {
                    int p = b.empty[i];
                    influence[p] = temp[p];
                }
            }
        }
    }
    float value(const SimBoard& b, int p, const Shape& a) {
        int s = b.us(), r = region[p], owner = owned[r];
        float own = field[s-1][p], enemy = field[2-s][p];
        float v = 1.75f*std::min(own,enemy);
        if (own > 0.38f && enemy < 0.15f && !a.save && !a.defend)
            v -= 1.85f*(own-enemy);
        if (enemy > 0.42f && own < 0.10f && !a.capture && !a.attack)
            v -= 1.35f*(enemy-own);
        if (space[r]<=16 && owner==s && !a.save) v -= 2.0f;
        if (space[r]<=10 && owner==3-s) {
            v -= 1.10f;
            if (vital[p]) v += 3.2f;
        }
        if (a.groups && a.liberties>=3 && enemy>0.08f) {
            int weakest=100;
            for (int d : dirs) if (b.color[p+d]==s) {
                int g=group(b.id[p+d]);
                if (eyes[g]<2) weakest=std::min(weakest,int(air[g]));
            }
            if (weakest<=3) v += 0.8f;
        }
        return v;
    }
};

struct EyeProof {
    Bits alive, secure, enclosed;
    struct Region {
        int point = 0, group[4]{}, n = 0;
        Bits border;
    };
    void build(const SimBoard& b, const Zones& zones) {
        std::vector<Region> candidates;
        int lookup[extent]{};
        for (int i=0; i<361; ++i) {
            int p=point(i);
            if (b.color[p]) { alive.put(b.id[p]); continue; }
            if (zones.region[p]!=p || !zones.owned[p] || zones.space[p]>24) continue;
            lookup[p]=int(candidates.size()+1);
            candidates.emplace_back();
            Region& r=candidates.back();
            r.point=p;
            for (int d : dirs) {
                int g=b.id[p+d];
                if (g && std::find(r.group,r.group+r.n,g)==r.group+r.n) r.group[r.n++]=g;
            }
        }
        for (int i=0; i<361-b.occupied; ++i) {
            int p=b.empty[i], k=lookup[zones.region[p]];
            if (!k) continue;
            Region& r=candidates[k-1];
            int seen[4], n=0;
            for (int d : dirs) {
                int g=b.id[p+d];
                if (g) { r.border.put(g); seen[n++]=g; }
            }
            int count=0;
            for (int j=0; j<r.n; ++j)
                if (std::find(seen,seen+n,r.group[j])!=seen+n) r.group[count++]=r.group[j];
            r.n=count;
        }
        auto surrounded = [&](const Region& r) {
            for (int j=0; j<8; ++j)
                if (r.border.w[j] & ~alive.w[j]) return false;
            return true;
        };
        for (;;) {
            uint16_t eyes[extent]{};
            for (const Region& r : candidates) if (r.n && surrounded(r))
                for (int j=0; j<r.n; ++j) ++eyes[r.group[j]];
            Bits next_alive{};
            alive.each([&](int g) { if (eyes[g]>=2) next_alive.put(g); });
            if (alive==next_alive) break;
            alive=next_alive;
        }
        for (const Region& r : candidates) if (surrounded(r)) {
            enclosed.put(r.point);
            if (r.n) secure.put(r.point);
        }
    }
};

inline float strategy(const SimBoard& b, const Surroundings& env, Zones& zones,
                      const EyeProof& proof, int p, const Shape& a) {
    int s=b.us(), r=zones.region[p], owner=zones.owned[r];
    if (proof.secure.has(r) && !a.capture) return -9.0f;
    float v=0;
    if (proof.enclosed.has(r) && !a.capture && !a.save)
        v-=owner==s ? 3.0f : (zones.space[r]<=14 ? 2.3f : 0.6f);
    int friendly[4], enemy[4], n=0, m=0;
    for (int d : dirs) {
        int q=p+d, id=b.id[q];
        if (!id) continue;
        int g=zones.group(id);
        if (b.color[q]==s) {
            if (std::find(friendly,friendly+n,g)==friendly+n) friendly[n++]=g;
        } else if (std::find(enemy,enemy+m,g)==enemy+m) enemy[m++]=g;
    }
    if (a.groups>=2 && n==1 && !a.save && !a.defend) v-=0.86f;
    if (a.opposing>=2 && m==1 && !a.capture && !a.attack) v-=0.72f;
    if (a.liberties>=2 && n>=2 && (m || a.enemy_diagonal)) v+=1.05f;
    if (a.liberties>=2 && m>=2 && (a.friends || a.diagonal)) v+=1.25f;
    if (zones.vital[p] && owner==s && n && zones.eyes[friendly[0]]<2 &&
        zones.air[friendly[0]]<=12) v+=4.2f;
    if (!owner && zones.space[r]<=8 && n && m && a.liberties>=2) v+=1.15f;
    float opening=std::max(0.0f,1.0f-b.occupied/115.0f);
    if (opening<=0 || a.capture || a.save) return v;
    int line=geo.loc[p]/10, other=geo.loc[p]%10;
    int own=env.distance[s][p], opp=env.distance[3-s][p];
    if (line<=1 && own>=3 && opp>=3) v-=2.1f*opening;
    if (line>=2 && line<=4 && other<=7 && a.room==4) {
        if (opp==3 && own>=3) v+=1.6f*opening;
        if (opp==4 && own>=3) v+=0.75f*opening;
        if (own>=3 && own<=5 && opp>=5) v+=1.2f*opening;
    }
    if (m && !n && !a.diagonal && own>=4 && !a.attack)
        v-=1.40f*opening;
    if (line>=3 && own<=2 && opp>=5) v-=0.85f*opening;
    return v;
}

struct Reach {
    struct Near { uint16_t point; uint8_t distance; float value; };
    std::vector<Near> nearby[extent];
    float difference[12][12][7]{};
    Reach() {
        float strength[12]={1,0.77f,0.56f,0.41f,0.29f,0.20f,0.135f,
                            0.086f,0.052f,0.028f,0.011f,0};
        auto owner=[&](int a,int e) {
            return (strength[a]-strength[e])/(0.34f+strength[a]+strength[e]);
        };
        for (int a=0; a<12; ++a) for (int e=0; e<12; ++e) for (int d=0; d<=6; ++d)
            difference[a][e][d]=owner(std::min(a,d),e)-owner(a,e);
        for (int i=0; i<361; ++i) for (int j=0; j<361; ++j) {
            int d=std::abs(i/19-j/19)+std::abs(i%19-j%19);
            if (d>6) continue;
            int q=point(j), line=geo.loc[q]/10;
            float w=line<=1 ? 1.32f : (line<=3 ? 1.00f : (line<=5 ? 0.65f : 0.39f));
            nearby[point(i)].push_back({uint16_t(q),uint8_t(d),w});
        }
    }
};
inline const Reach reach;

struct OpenSpace {
    float gain[extent]{};
    OpenSpace(const SimBoard& b, const Surroundings& env, int depth) {
        if (b.occupied>=175 || depth>2) return;
        int side=b.us();
        float scale=0.20f*(1.0f-0.5f*b.occupied/175.0f)*(depth>=2?0.7f:1);
        for (int i=0; i<361-b.occupied; ++i) {
            int p=b.empty[i];
            float sum=0;
            for (const auto& n : reach.nearby[p]) {
                int q=n.point;
                if (b.color[q]) continue;
                int a=std::min(11,int(env.distance[side][q]));
                int e=std::min(11,int(env.distance[3-side][q]));
                sum+=reach.difference[a][e][n.distance]*n.value;
            }
            float support=env.distance[side][p]>=4 && env.distance[3-side][p]<=2 ? 0.62f : 1.0f;
            gain[p]=scale*sum*support;
        }
    }
};

inline float exchange_cost(const SimBoard& b, const Surroundings& env, int p, const Shape& a) {
    float opening=std::max(0.0f,1.0f-b.occupied/150.0f);
    if (opening==0) return 0;
    int line=geo.loc[p]/10, other=geo.loc[p]%10;
    int s=b.us();
    float v=0;
    if (std::min(env.distance[s][p],env.distance[3-s][p])>=7 && line>=2 && line<=3 && other<=5)
        v+=1.4f-0.85f*std::abs(other-3);
    if (a.groups==1 && a.opposing==1 && !a.save && !a.capture && !a.attack) {
        int own=0, foe=0;
        for (int d : dirs) {
            int q=p+d;
            if (b.color[q]==s) own=b.id[q];
            if (b.color[q]==3-s) foe=b.id[q];
        }
        if (b.num[own]>=4 && b.num[foe]>=4 && b.size[own]+b.size[foe]>=5) v-=2.10f;
    }
    if (a.capture==1 && !a.save && a.groups<=1 && a.opposing<=1) v-=1.45f;
    if (a.save==1 && a.opposing<=1 && !a.capture && a.liberties<=3) v-=1.50f;
    if (a.attack==1 && !a.save && !a.capture) v-=0.90f;
    return opening*v;
}


struct Forest {
    static constexpr int features=24, depth=6, trees=8, reservoir_limit=165000;
    using Input=std::array<uint8_t,features>;
    struct Row { Input input; int8_t target; };
    struct Tree {
        uint8_t feature[depth]{}, cut[depth]{};
        float prediction[1<<depth]{};
        int leaf(const Input& x) const {
            int index=0;
            for (int d=0; d<depth; ++d) index|=int(x[feature[d]]>cut[d])<<d;
            return index;
        }
    };
    std::array<Tree,trees> ensemble{};
    std::vector<Row> reservoir;
    uint32_t seen=0;
    bool ready=false;
    uint64_t mask[features][32]{};
    uint8_t used[features]{};
    int n_used=0;
    void rebuild() {
        std::memset(mask,0,sizeof mask);
        bool active[features]{};
        n_used=0;
        for (int t=0; t<trees; ++t) for (int d=0; d<depth; ++d) {
            int f=ensemble[t].feature[d], threshold=ensemble[t].cut[d];
            if (f>=features || threshold>31) { ready=false; return; }
            if (!active[f]) { used[n_used++]=uint8_t(f); active[f]=true; }
            uint64_t bit=1ULL<<(t*depth+d);
            for (int value=threshold+1; value<32; ++value) mask[f][value]|=bit;
        }
    }
    void observe(const Input& x, int y, Random& rng) {
        ++seen;
        if (int(reservoir.size())<reservoir_limit) reservoir.push_back({x,int8_t(y)});
        else {
            uint32_t j=uint32_t((uint64_t(rng.draw())*seen)>>32);
            if (j<reservoir_limit) reservoir[j]={x,int8_t(y)};
        }
    }
    float predict(const Input& x) const {
        uint64_t indices=0;
        for (int j=0; j<n_used; ++j) {
            int f=used[j]; indices|=mask[f][x[f]];
        }
        float sum=0;
        for (const Tree& t : ensemble) {
            sum+=t.prediction[indices&((1<<depth)-1)]; indices>>=depth;
        }
        return sum/trees;
    }
    void train(Random& rng) {
        if (reservoir.size()<1000) return;
        struct Bin { int sum=0, count=0; };
        const int n=std::min(53000,int(reservoir.size()));
        std::vector<int> bag(n), leaf(n);
        for (Tree& tree : ensemble) {
            for (int i=0; i<n; ++i) { bag[i]=rng.index(int(reservoir.size())); leaf[i]=0; }
            for (int d=0; d<depth; ++d) {
                int leaves=1<<d, used[features]{}, best_feature=0, best_cut=0;
                double best=-1;
                for (int j=0; j<9; ++j) {
                    int feature=rng.index(features);
                    while (used[feature]) feature=(feature+1)%features;
                    used[feature]=1;
                    Bin hist[1<<(depth-1)][32]{};
                    for (int i=0; i<n; ++i) {
                        const Row& row=reservoir[bag[i]];
                        Bin& b=hist[leaf[i]][row.input[feature]];
                        ++b.count; b.sum+=row.target;
                    }
                    double split[31]{};
                    for (int node=0; node<leaves; ++node) {
                        int total=0, sum=0;
                        for (const Bin& bin : hist[node]) { total+=bin.count; sum+=bin.sum; }
                        int a=0, sa=0;
                        for (int cut=0; cut<31; ++cut) {
                            a+=hist[node][cut].count;
                            sa+=hist[node][cut].sum;
                            int b=total-a, sb=sum-sa;
                            if (a<12 || b<12) continue;
                            double l=double(sa)/a, r=double(sb)/b;
                            split[cut]+=(double(a)*b/total)*(l-r)*(l-r);
                        }
                    }
                    for (int cut=0; cut<31; ++cut) if (split[cut]>best) {
                        best=split[cut]; best_feature=feature; best_cut=cut;
                    }
                }
                tree.feature[d]=uint8_t(best_feature); tree.cut[d]=uint8_t(best_cut);
                for (int i=0; i<n; ++i)
                    leaf[i]|=int(reservoir[bag[i]].input[best_feature]>best_cut)<<d;
            }
            Bin bins[1<<depth]{};
            for (const Row& row : reservoir) {
                Bin& bin=bins[tree.leaf(row.input)]; ++bin.count; bin.sum+=row.target;
            }
            for (int j=0; j<(1<<depth); ++j)
                tree.prediction[j]=float(bins[j].sum)/(bins[j].count+16);
        }
        ready=true; rebuild();
    }
    void save(std::ostream& os) const {
        uint32_t n=uint32_t(reservoir.size()), active=ready;
        os.write(reinterpret_cast<const char*>(&seen),sizeof(seen));
        os.write(reinterpret_cast<const char*>(&n),sizeof(n));
        os.write(reinterpret_cast<const char*>(&active),sizeof(active));
        os.write(reinterpret_cast<const char*>(ensemble.data()),sizeof(ensemble));
        if (n) os.write(reinterpret_cast<const char*>(reservoir.data()),n*sizeof(Row));
    }
    void load(std::istream& is) {
        uint32_t n=0, active=0;
        is.read(reinterpret_cast<char*>(&seen),sizeof(seen));
        is.read(reinterpret_cast<char*>(&n),sizeof(n));
        is.read(reinterpret_cast<char*>(&active),sizeof(active));
        if (!is || n>reservoir_limit) return;
        is.read(reinterpret_cast<char*>(ensemble.data()),sizeof(ensemble));
        reservoir.resize(n);
        if (n) is.read(reinterpret_cast<char*>(reservoir.data()),n*sizeof(Row));
        ready=is && active;
        if (ready) rebuild();
    }
    static uint8_t clip(int x) { return uint8_t(std::clamp(x,0,31)); }
};

struct Canonical {
    uint16_t code[2][65536]{};
    Canonical() {
        for (int side = 1; side <= 2; ++side) for (int u = 0; u < 65536; ++u) {
            int v[8];
            for (int i = 0; i < 8; ++i) {
                int c = (u >> (2*i)) & 3;
                v[i] = (side == 2 && (c == 1 || c == 2)) ? 3-c : c;
            }
            int best = 65535;
            for (int rot = 0; rot < 4; ++rot) for (int flip = 0; flip <= 1; ++flip) {
                int x = 0;
                for (int i = 0; i < 4; ++i) {
                    x |= v[(rot+(flip ? 4-i : i))%4] << (2*i);
                    x |= v[4+(rot+(flip ? 7-i : i))%4] << (8+2*i);
                }
                best = std::min(best,x);
            }
            code[side-1][u] = best;
        }
    }
};
inline const Canonical canonical;

template<class B> inline int pattern_at(const B& b, int p, int scale) {
    int code = 0;
    for (int k = 0; k < 8; ++k) code |= int(b.color[p+scale*ring[k]]) << (2*k);
    return code;
}
inline int inner_pattern(const Board& b, int p) { return pattern_at(b,p,1); }
inline int inner_pattern(const SimBoard& b, int p) { return b.pattern[p]; }


struct WiderGeometry {
    uint16_t far[extent][8]{};
    uint16_t knight[2][65536]{};
    WiderGeometry() {
        for (int i=0; i<361; ++i) {
            int p=point(i);
            for (int k=0; k<8; ++k) {
                int off=3*ring[k], q=p+off;
                int dy=(ring[k]+stride/2)/stride;
                if (ring[k]<0) dy=-((-ring[k]+stride/2)/stride);
                int dx=ring[k]-dy*stride;
                int x=i%19+3*dx, y=i/19+3*dy;
                far[p][k]=(x>=0 && x<19 && y>=0 && y<19)?q:0;
            }
        }
        for (int c=1; c<=2; ++c) for (int code=0; code<65536; ++code) {
            int v[8], best=65535;
            for (int k=0; k<8; ++k) {
                int side=(code>>(2*k))&3;
                v[k]=(c==2 && side==1)?2:((c==2 && side==2)?1:side);
            }
            for (int rot=0; rot<8; rot+=2) for (int flip=0; flip<2; ++flip) {
                int hash=0;
                for (int k=0; k<8; ++k) hash|=v[(rot+(flip?7-k:k))%8]<<(2*k);
                best=std::min(best,hash);
            }
            knight[c-1][code]=best;
        }
    }
};
inline const WiderGeometry wider_geometry;

struct Features {
    // The tables cover local shape, wider shape, distance and line, liberties, and recent play.
    static constexpr int wide = 65536, location = wide+131072;
    static constexpr int tactics = location+4*10*5*7*7;
    static constexpr int reply = tactics+5*5*5*4*4*3;
    static constexpr int total = reply+4*6*6*5*3;
    static constexpr int extended_size=262144;
    int key[5], wider_key[2];
    Forest::Input input{};
    template<class B> static Forest::Input local_input(const B& b,int p,const Shape& a,int own,int enemy) {
        int loc=geo.loc[p], us=b.us(), code=inner_pattern(b,p);
        int dist=b.last?geo.dist[b.last][p]:80;
        auto clip=Forest::clip;
        return {clip(b.occupied/12),clip(loc/10),clip(loc%10),clip(own),
               clip(enemy),clip(dist),clip(a.room),clip(a.friends),
               clip(a.enemies),clip(a.diagonal),clip(a.enemy_diagonal),clip(a.groups),
               clip(a.opposing),clip(a.mass),clip(a.liberties),clip(a.save),
               clip(a.capture),clip(a.attack),clip(a.defend),clip(a.pressure),
               clip(a.weak_links),clip(patterns.table[us-1][code].reply/4),
               clip(b.prev ? geo.dist[b.prev][p] : 31),clip(a.walls)};
    }
    template<class B>
    Features(const B& b, const Surroundings& env, int p, const Shape& a) {
        int us = b.us(), code = inner_pattern(b,p);
        int inner = canonical.code[us-1][code], outer = canonical.code[us-1][pattern_at(b,p,2)];
        uint32_t joint = uint32_t(inner)*65536u+outer;
        joint ^= joint>>16;
        joint *= 0x85ebca6bu;
        joint ^= joint>>13;
        key[0] = inner;
        key[1] = wide + (joint & 131071);
        int phase = (b.occupied>=45)+(b.occupied>=120)+(b.occupied>=225);
        int loc = geo.loc[p];
        int dl = std::min(6,int(env.distance[us][p])-1);
        int de = std::min(6,int(env.distance[3-us][p])-1);
        key[2] = location+((((phase*10+loc/10)*5+loc%10/2)*7+dl)*7+de);
        auto band = [](int n) { return (n>0)+(n>1)+(n>3)+(n>7); };
        int cap = band(a.capture), save = band(a.save), attack = band(a.attack);
        int libs = std::min(3,std::max(0,a.liberties-1));
        int links = std::min(3,a.groups+(a.opposing>=2));
        int defend = (a.defend!=0)+(a.defend>2);
        key[3] = tactics+(((((cap*5+save)*5+attack)*4+libs)*4+links)*3+defend);
        int dist = b.last ? geo.dist[b.last][p] : 80;
        int near = (dist>2)+(dist>3)+(dist>5)+(dist>8)+(dist>14);
        int pattern = std::min(5,int(patterns.table[us-1][code].reply)/14);
        int type = cap ? 4 : (save ? 3 : (attack ? 2 : (a.enemies ? 1 : 0)));
        key[4] = reply+((((phase*6+near)*6+pattern)*5+type)*3+std::min(2,loc/10));
        constexpr int knights[8]={1-2*stride,2-stride,2+stride,1+2*stride,
                                  2*stride-1,stride-2,-2-stride,-1-2*stride};
        int kcode=0, far=0;
        for (int k=0; k<8; ++k) {
            kcode|=int(b.color[p+knights[k]])<<(2*k);
            far|=int(b.color[wider_geometry.far[p][k]])<<(2*k);
        }
        int knight=wider_geometry.knight[us-1][kcode];
        int distant=canonical.code[us-1][far];
        auto bucket=[](uint32_t x) {
            x^=x>>15; x*=0x2c1b3c6du; x^=x>>12; return int(x&131071);
        };
        wider_key[0]=bucket(uint32_t(knight)*65536u+inner);
        wider_key[1]=131072+bucket((uint32_t(distant)*65536u+outer)^(0x9e3779b9u*unsigned(loc/10)));
        input=local_input(b,p,a,env.distance[us][p],env.distance[3-us][p]);


    }
};


struct Ownership {
    // Candidate features are indexed relative to the side to play.
    static constexpr int shape_base = 4*3*7*7*5;
    static constexpr int strength_base = shape_base + 3*65536;
    static constexpr int point_count = strength_base + 4*3*9*9*5*4;
    static constexpr int army_base = point_count+3*2*6*5*5*5*4;
    static constexpr int count = army_base+3*2*6*4*4*4*4;
    struct Sample { float score = 0, n = 0; };
    Forest forest;
    std::vector<Sample> samples;
    std::vector<float> mean, reliability;
    struct ChainFeatures {
        int local, army;
        float survives;
    };
    static ChainFeatures chain_features(const SimBoard& b, Zones& z, int g) {
        int c=b.color[g], army=z.group(g), libs=b.num[g], size=b.size[g];
        int open=0, join=0, contested=0, possible_eye=0;
        b.air[g].each([&](int p) {
            int empty=0, enemies=0;
            bool connection=false;
            for (int d : dirs) {
                int q=p+d, s=b.color[q];
                empty+=s==0;
                enemies+=s==3-c;
                if (s==c && b.id[q]!=g && b.num[b.id[q]]>=3) connection=true;
            }
            open += empty>=2 && enemies<=1;
            contested += enemies>0;
            join += connection;
            possible_eye += !enemies && empty<=1;
        });
        int turn=c==b.us(), phase=(b.occupied>=100)+(b.occupied>=215);
        int lib=(libs>=2)+(libs>=3)+(libs>=4)+(libs>=6)+(libs>=10);
        int mass=(size>=2)+(size>=4)+(size>=8)+(size>=16);
        int eyes=std::min(3,int(z.eyes[army]));
        int o=std::min(open,4), j=std::min(join,3), e=std::min(possible_eye,3);
        int enemy=std::min(4,4*contested/std::max(1,libs));
        int local=point_count+(((((phase*2+turn)*6+lib)*5+mass)*5+o)*5+enemy)*4+j;
        int army_area=(z.stones[army]>=3)+(z.stones[army]>=7)+(z.stones[army]>=15);
        int larger_air=(z.air[army]>=4)+(z.air[army]>=7)+(z.air[army]>=12);
        int army_key=army_base+(((((phase*2+turn)*6+lib)*4+eyes)*4+e)*4+army_area)*4+larger_air;
        float survives=eyes>=2 ? 0.995f : std::clamp(0.42f+0.048f*std::min(8,libs)
                       +0.044f*o+0.065f*j+0.09f*std::min(2,e)-0.023f*enemy,0.15f,0.98f);
        if (libs==1 && !turn) survives=0.15f+0.07f*j;
        return {local,army_key,survives};
    }
    float chain_survival(const ChainFeatures& f) const {
        if (mean.empty()) return f.survives;
        float a=1.55f*reliability[f.local], b=1.2f*reliability[f.army];
        return (0.35f*f.survives + a*mean[f.local] + b*mean[f.army])/(0.35f+a+b);
    }
    struct Keys { int spatial, shape, strength; float guess; };
    static Keys features(const SimBoard& b, const Surroundings& env, Zones& zones, int p) {
        int s = b.us(), c = b.color[p];
        int kind = c==0 ? 0 : (c==s ? 1 : 2);
        int phase = (b.occupied>=55)+(b.occupied>=135)+(b.occupied>=235);
        int a = std::min(6,int(env.distance[s][p]));
        int e = std::min(6,int(env.distance[3-s][p]));
        int spatial = (((phase*3+kind)*7+a)*7+e)*5 + std::min(4,geo.loc[p]/10);
        int shape = shape_base+kind*65536+canonical.code[s-1][b.pattern[p]];
        float own = zones.field[s-1][p], enemy = zones.field[2-s][p];
        int ia = std::min(8,int(own*10.0f)), ie = std::min(8,int(enemy*10.0f));
        int life = 0, eyes = 0;
        if (c) {
            int g = b.id[p], army = zones.group(g);
            int libs = b.num[g]; life = (libs>=2)+(libs>=3)+(libs>=5)+(libs>=8);
            eyes = std::min(3,int(zones.eyes[army]) + (zones.air[army]>=11));
        } else {
            int r = zones.region[p], owner = zones.owned[r];
            life = !owner ? 0 : (owner==s ? 1 : 2) + 2*(zones.space[r]<=10);
            eyes = (zones.space[r]<=2)+(zones.space[r]<=6)+(zones.space[r]<=15);
        }
        int strength = strength_base + ((((phase*3+kind)*9+ia)*9+ie)*5+life)*4+eyes;
        float difference = own-enemy;
        float guess = std::clamp(1.8f*difference+.068f*(e-a),-0.90f,0.90f);
        return {spatial,shape,strength,guess};
    }
    void prepare() {
        if (samples.empty()) return;
        mean.resize(count);
        reliability.resize(count);
        for (int j=0; j<count; ++j) {
            const Sample& x = samples[j];
            mean[j] = x.score/(x.n+0.01f);
            reliability[j] = x.n/(x.n + (j<shape_base ? 90 : (j<point_count ? 130 : 45)));
        }
    }
    static Forest::Input forest_input(const SimBoard& b, const Surroundings& env, Zones& zones, int p) {
        int s=b.us(), c=b.color[p], g=b.id[p], army=g ? zones.group(g) : 0, r=zones.region[p];
        const auto& pat=b.shape(p);
        auto clip=Forest::clip;
        int weak_own=6, weak_foe=6;
        for (int d : dirs) {
            int q=p+d, neighbour=b.id[q];
            if (b.color[q]==s) weak_own=std::min(weak_own,int(b.num[neighbour]));
            if (b.color[q]==3-s) weak_foe=std::min(weak_foe,int(b.num[neighbour]));
        }
        int region=zones.owned[r];
        return {clip(c==0?0:(c==s?1:2)),clip(b.occupied/12),clip(geo.loc[p]/10),clip(geo.loc[p]%10),
                clip(env.distance[s][p]),clip(env.distance[3-s][p]),clip(int(zones.field[s-1][p]*18)),
                clip(int(zones.field[2-s][p]*18)),clip(!region?0:(region==s?1:2)),clip(zones.space[r]),
                clip(zones.degree[p]),clip(zones.vital[p]),clip(b.num[g]),clip(b.size[g]),
                clip(zones.eyes[army]),clip(zones.air[army]),clip(zones.stones[army]),clip(pat.empty),
                clip(pat.ours),clip(pat.theirs),clip(pat.diagonals),clip(weak_own),clip(weak_foe),
                clip(b.last?geo.dist[b.last][p]:31)};
    }
    struct ScoreCalibration {
        struct Band {
            float intercept=0, slope=1, forest_mix=0.47f, probability[51]{};
            int samples=0;
        };
        Band bands[6][2];
        const Band& band(const SimBoard& b) const {
            return bands[std::min(5,b.occupied/60)][b.us()-1];
        }
        float correct(const SimBoard& b,float raw) const {
            const auto& fit=band(b);
            return fit.samples>=160 ? fit.intercept+fit.slope*raw : raw;
        }
        float chance(const SimBoard& b,float score) const {
            const auto& fit=band(b);
            float raw=(score-fit.intercept)/fit.slope;
            float pos=std::clamp(25.0f+(raw-komi)/4.0f,0.0f,50.0f);
            int lo=int(pos), hi=std::min(50,lo+1);
            return fit.probability[lo]+(pos-lo)*(fit.probability[hi]-fit.probability[lo]);
        }
    } calibration;

    void calibrate(const std::vector<task::Game>& games) {
        struct Example { float table, difference, outcome; };
        struct Stats {
            double x=0,y=0,xx=0,xy=0, improvement=0, variance=0;
            int n=0, won[51]{}, count[51]{};
            std::vector<Example> examples;
        };
        Stats sums[6][2]{};
        task::each(games,[&](int game,const Board& b,const History&,const task::Move&,float margin) {
            if ((b.ply+5+game)%19 || !std::isfinite(margin)) return;
            SimBoard position(b);
            uint8_t owners[extent];
            float table=0,trees=0,y=margin+komi;
            raw_estimate(position,owners,&table,&trees);
            float difference=trees-table;
            Stats& a=sums[std::min(5,b.occupied/60)][b.us()-1];
            ++a.n; a.improvement+=(y-table)*difference; a.variance+=difference*difference;
            a.examples.push_back({table,difference,y});
        });
        for (int phase=0;phase<6;++phase) for (int s=0;s<2;++s) {
            Stats& a=sums[phase][s];
            if (a.n<160) continue;
            auto& band=calibration.bands[phase][s];
            band.samples=a.n;
            band.forest_mix=forest.ready?float(std::clamp((a.improvement+0.36*800)/(a.variance+800),0.0,0.78)):0;
            for (const auto& example : a.examples) {
                double x=example.table+band.forest_mix*example.difference, y=example.outcome;
                a.x+=x; a.y+=y; a.xx+=x*x; a.xy+=x*y;
                int bucket=std::clamp(int(std::floor(25.5+(x-komi)/4)),0,50);
                ++a.count[bucket]; a.won[bucket]+=y>komi;
            }
            double variance=std::max(0.0,a.xx-a.x*a.x/a.n);
            double covariance=a.xy-a.x*a.y/a.n, regularizer=3000;
            band.slope=float(std::clamp((covariance+regularizer)/(variance+regularizer),0.64,1.65));
            band.intercept=float(std::clamp((a.y-band.slope*a.x)/(a.n+80),-10.0,10.0));
            struct Pool { int begin,end; double wins,games; };
            Pool pools[51]; int n=0;
            for (int j=0;j<51;++j) {
                double lead=4.0*(j-25);
                double prior=0.5+0.49*lead/(std::abs(lead)+18);
                double wins=10*prior+a.won[j], count=10+a.count[j];
                for (int k : {j-1,j+1}) if (k>=0 && k<=50) {
                    wins+=0.34*a.won[k]; count+=0.34*a.count[k];
                }
                pools[n++]={j,j,wins,count};
                while(n>=2 && pools[n-2].wins*pools[n-1].games>pools[n-1].wins*pools[n-2].games) {
                    pools[n-2].wins+=pools[n-1].wins;
                    pools[n-2].games+=pools[n-1].games;
                    pools[n-2].end=pools[n-1].end; --n;
                }
            }
            for (int k=0;k<n;++k) for (int j=pools[k].begin;j<=pools[k].end;++j)
                band.probability[j]=float(pools[k].wins/pools[k].games);
        }
    }

    float estimate(const SimBoard& b, uint8_t* owners) const {
        return calibration.correct(b,raw_estimate(b,owners));
    }
    float raw_estimate(const SimBoard& b, uint8_t* owners,float* tables=nullptr,float* trees=nullptr) const {
        float mix=calibration.band(b).forest_mix;
        bool predict=forest.ready && (mix>0.0001f || trees!=nullptr);
        float table_score=0,tree_score=0;
        Surroundings env(b);
        Zones zones(b);
        float survival[extent]{}, chain_prediction[extent]{};
        for (int i=0; i<361; ++i) {
            int g=point(i);
            if (b.id[g]==g) {
                survival[g]=chain_survival(chain_features(b,zones,g));
                if (predict) chain_prediction[g]=forest.predict(forest_input(b,env,zones,g));
            }
        }
        float score = 0;
        int s = b.us();
        for (int i=0; i<361; ++i) {
            int p=point(i);
            Keys f = features(b,env,zones,p);
            float value = f.guess;
            if (!mean.empty()) {
                float a = 1.35f*reliability[f.spatial], t = 0.70f*reliability[f.shape];
                float z = 2.1f*reliability[f.strength];
                value = (0.16f*value+a*mean[f.spatial]+t*mean[f.shape]+z*mean[f.strength]) /
                        (0.16f+a+t+z);
            }
            if (b.color[p]) {
                float alive=2*survival[b.id[p]]-1;
                if (b.color[p]!=s) alive=-alive;
                value=0.52f*value+0.48f*alive;
            } else {
                float death_shift=0.0f;
                for (int d : dirs) {
                    int q=p+d, g=b.id[q];
                    if (g && survival[g]<0.59f)
                        death_shift+=(b.color[q]==s ? -1.0f : 1.0f)*(0.59f-survival[g]);
                }
                value=std::clamp(value+0.40f*death_shift,-1.0f,1.0f);
            }
            float predicted=value;
            if (predict)
                predicted=b.color[p]?chain_prediction[b.id[p]]:forest.predict(forest_input(b,env,zones,p));
            if (tables) table_score+=s==1?value:-value;
            if (trees) tree_score+=s==1?predicted:-predicted;
            value+=mix*(predicted-value);
            float black = s==1 ? value : -value;
            score += black;
            owners[p] = black>0.30f ? 1 : (black< -0.30f ? 2 : 0);
        }
        if (tables) *tables=table_score;
        if (trees) *trees=tree_score;
        return score;
    }
    void fit(const std::vector<task::Game>& games, Random& rng) {
        samples.resize(count);
        int game_index = 0;
        for (const auto& game : games) {
            Board end;
            History h{};
            for (const auto& m : game.moves) end.play(m.played,h);
            SimBoard final_board(end);
            uint8_t final_owner[extent];
            final_board.area(final_owner);
            Board b;
            h = {};
            for (const auto& m : game.moves) {
                if (b.ply%8 == game_index%8) {
                    SimBoard position(b);
                    Surroundings env(b);
                    Zones zones(position);
                    int s=b.us();
                    for (int j=0; j<12; ++j) {
                        int p=point(rng.index(361)), owner=final_owner[p];
                        forest.observe(forest_input(position,env,zones,p),owner ? (owner==s?1:-1) : 0,rng);
                    }
                    for (int i=0; i<361; ++i) {
                        int g=point(i);
                        if (b.id[g]!=g) continue;
                        int kept=0;
                        b.stones(g,[&](int p) { kept+=final_owner[p]==b.color[g]; });
                        float weight=std::sqrt(float(std::min(25,int(b.size[g]))));
                        float y=weight*kept/b.size[g];
                        auto f=chain_features(position,zones,g);
                        for (int j : {f.local,f.army}) { samples[j].n+=weight; samples[j].score+=y; }
                    }
                    for (int i=0; i<361; ++i) {
                        int p=point(i), owner=final_owner[p];
                        float label = owner ? (owner==s ? 1.0f : -1.0f) : 0.0f;
                        Keys f=features(position,env,zones,p);
                        for (int j : {f.spatial,f.shape,f.strength}) {
                            samples[j].score += label;
                            samples[j].n += 1.0f;
                        }
                    }
                }
                b.play(m.played,h);
            }
            ++game_index;
        }
        forest.train(rng);
        prepare();
        calibrate(games);
    }
};
struct Model {
    struct Bin { float selected = 0, prior = 0, uniform = 0; };
    Ownership ownership;
    Forest policy_forest;
    bool current_policy=false;
    static float policy_fraction(int occupied) {
        return 0.18f+0.82f*std::clamp((occupied-45)/138.0f,0.0f,1.0f);
    }
    int rollout_weight(int us,uint16_t pattern,int occupied) const {
        int w=rollout[canonical.code[us-1][pattern]];
        return int(22.5f+policy_fraction(occupied)*(w-22));
    }
    std::vector<Bin> bins;
    std::vector<float> adjustment, wider_adjustment;
    std::vector<Bin> wider_bins;
    std::vector<uint8_t> rollout;
    bool active() const { return !adjustment.empty(); }
    void prepare() {
        if (!wider_bins.empty()) {
            wider_adjustment.resize(wider_bins.size());
            for (int i=0; i<int(wider_bins.size()); ++i) {
                const Bin& b=wider_bins[i];
                wider_adjustment[i]=std::clamp(std::log((b.selected+18)/(b.prior+18)),-2.5f,2.5f);
            }
        }
        adjustment.resize(Features::total);
        rollout.resize(65536);
        for (int i = 0; i < Features::total; ++i) {
            const Bin& b = bins[i];
            float smooth = i < Features::wide ? 12 : (i < Features::location ? 18 : 10);
            float x = std::log((b.selected+smooth)/(b.prior+smooth));
            adjustment[i] = std::clamp(x,-2.6f,2.6f);
            if (i < Features::wide) {
                float relative = (b.selected+18)/(b.uniform+18);
                rollout[i] = uint8_t(std::clamp(22*std::sqrt(relative),4.0f,135.0f));
            }
        }
    }
    float evaluate(const Features& f) const {
        const auto& a = adjustment;
        float wider=wider_adjustment.empty()?0.0f:
            0.48f*wider_adjustment[f.wider_key[0]]+0.56f*wider_adjustment[f.wider_key[1]];
        float correction=0;
        if (policy_forest.ready) {
            float evidence=std::clamp(policy_forest.predict(f.input),-0.82f,0.82f);
            static const auto odds=[] {
                std::array<float,1025> table{};
                for (int i=0; i<=1024; ++i) {
                    float x=std::clamp((i-512)/512.0f,-0.82f,0.82f);
                    table[i]=0.61f*std::log((1+x)/(1-x));
                }
                return table;
            }();
            correction=odds[int(512.5f+512*evidence)];
        }
        float total=correction + wider + 0.66f*a[f.key[0]] + 0.48f*a[f.key[1]] + 0.80f*a[f.key[2]]
             + 0.63f*a[f.key[3]] + 0.44f*a[f.key[4]];
        float fraction=policy_fraction(12*f.input[0]);
        if (std::max(f.input[15],f.input[16])>=4) fraction=std::max(fraction,0.56f);
        return fraction*std::clamp(total,-4.0f,4.0f);
    }
    void ablate(unsigned mask) {
        if (mask & 1) { adjustment.clear(); rollout.clear(); }
    }
    void load(std::istream& is) {
        uint32_t tag = 0;
        if (!is.read(reinterpret_cast<char*>(&tag),sizeof(tag)) || (tag != 0x474f1901u && tag != 0x474f1902u && tag != 0x474f1903u))
            return;
        bins.resize(Features::total);
        if (!is.read(reinterpret_cast<char*>(bins.data()),sizeof(Bin)*bins.size())) {
            bins.clear();
            return;
        }
        if (tag == 0x474f1902u || tag == 0x474f1903u) {
            size_t saved=(tag==0x474f1902u ? Ownership::point_count : Ownership::count);
            ownership.samples.resize(Ownership::count);
            if (!is.read(reinterpret_cast<char*>(ownership.samples.data()),
                         saved*sizeof(Ownership::Sample))) ownership.samples.clear();
            ownership.prepare();
            uint32_t extension=0;
            if (tag==0x474f1903u && is.read(reinterpret_cast<char*>(&extension),sizeof(extension)) &&
                extension==0x57494445u) {
                wider_bins.resize(Features::extended_size);
                if (!is.read(reinterpret_cast<char*>(wider_bins.data()),wider_bins.size()*sizeof(Bin)))
                    wider_bins.clear();
                uint32_t tag2=0;
                if (is.peek()!=std::char_traits<char>::eof() &&
                    is.read(reinterpret_cast<char*>(&tag2),sizeof(tag2)) && tag2==0x46535433u) {
                    ownership.forest.load(is);
                    policy_forest.load(is);
                    uint32_t score_tag=0;
                    if (is.peek()!=std::char_traits<char>::eof() &&
                        is.read(reinterpret_cast<char*>(&score_tag),sizeof(score_tag)) && score_tag==0x43414c34u) {
                        is.read(reinterpret_cast<char*>(&ownership.calibration),sizeof(ownership.calibration));
                        current_policy=bool(is);
                    }
                }
            }
        }
        prepare();
    }
    void save(std::ostream& os) const {
        if (bins.empty()) return;
        uint32_t tag = ownership.samples.empty() ? 0x474f1901u : 0x474f1903u;
        os.write(reinterpret_cast<const char*>(&tag),sizeof(tag));
        os.write(reinterpret_cast<const char*>(bins.data()),sizeof(Bin)*bins.size());
        if (tag == 0x474f1903u) os.write(reinterpret_cast<const char*>(ownership.samples.data()),
                                         ownership.samples.size()*sizeof(Ownership::Sample));
        if (tag==0x474f1903u && !wider_bins.empty()) {
            uint32_t extension=0x57494445u;
            os.write(reinterpret_cast<const char*>(&extension),sizeof(extension));
            os.write(reinterpret_cast<const char*>(wider_bins.data()),wider_bins.size()*sizeof(Bin));
            uint32_t tag2=0x46535433u;
            os.write(reinterpret_cast<const char*>(&tag2),sizeof(tag2));
            ownership.forest.save(os);
            policy_forest.save(os);
            uint32_t score_tag=0x43414c34u;
            os.write(reinterpret_cast<const char*>(&score_tag),sizeof(score_tag));
            os.write(reinterpret_cast<const char*>(&ownership.calibration),sizeof(ownership.calibration));
        }
    }
    void fit(const std::vector<task::Game>& games, uint64_t seed) {
        Random rng(seed);
        if (!current_policy) {
            bins.clear(); wider_bins.clear(); policy_forest=Forest{};
        }
        current_policy=true;
        ownership.fit(games,rng);
        wider_bins.resize(Features::extended_size);
        bins.resize(Features::total);
        task::each(games,[&](int, const Board& b, const History& h, const task::Move& m, float margin) {
            if (!m.played) return;
            Surroundings env(b);
            SimBoard position(b);
            Zones zones(position);
            OpenSpace space(position,env,0);
            EyeProof proof;
            float target[extent]{}, base[extent], mass = 0, expected = 0;
            for (auto [p,n] : m.visits) if (p) {
                target[p] = float(n)*std::sqrt(std::sqrt(float(n)));
                mass += target[p];
            }
            if (mass <= 0) return;
            std::vector<std::pair<int,Features>> obs;
            obs.reserve(361-b.occupied);
            for (int j = 0; j < 361; ++j) {
                int p = point(j);
                if (!b.legal(p,h)) continue;
                Shape shape = inspect(b,p);
                if ((shape.eye && !shape.save) || (shape.liberties <= 1 && !shape.capture && shape.mass>1))
                    continue;
                float v=move_value(b,env,p,shape)+0.48f*zones.value(position,p,shape)
                        +0.32f*strategy(position,env,zones,proof,p,shape)+0.18f*space.gain[p]
                        +0.38f*exchange_cost(position,env,p,shape);
                base[p]=std::exp(0.61f*std::min(22.0f,v));
                expected += base[p];
                obs.emplace_back(p,Features(b,env,p,shape));
            }
            if (obs.empty()) return;
            if (b.ply%3==0) {
                float available=0;
                for (const auto& [p,f] : obs) available+=target[p];
                if (available>0) for (int j=0; j<4; ++j) {
                    bool selected=j<2;
                    float threshold=rng.unit()*(selected?available:expected);
                    for (const auto& [p,f] : obs) {
                        threshold-=selected?target[p]:base[p];
                        if (threshold<=0) { policy_forest.observe(f.input,selected?1:-1,rng); break; }
                    }
                }
            }
            float weight = (margin*(b.us()==1?1:-1) > 0) ? 1.28f : 0.72f;
            float uniform = weight/obs.size();
            for (const auto& item : obs) {
                int p = item.first;
                float y = target[p]*(weight/mass), x = base[p]*(weight/expected);
                for (int i : item.second.wider_key) {
                    Bin& bin=wider_bins[i];
                    bin.selected+=y; bin.prior+=x;
                }
                for (int i : item.second.key) {
                    Bin& bin = bins[i];
                    bin.selected += y;
                    bin.prior += x;
                    bin.uniform += uniform;
                }
            }
        });
        policy_forest.train(rng);
        prepare();
    }
};

struct Ladder {
    History& history;
    int remaining;
    // Returns 1 for a forced capture, -1 for an escape to three liberties, 0 if undecided.
    int read(const SimBoard& b, int anchor, int defender, int depth) {
        if (b.color[anchor] != defender) return 1;
        int g = b.id[anchor], libs = b.num[g];
        if (libs >= 3) return -1;
        if (!remaining || depth >= 48 || b.ply >= limit) return 0;
        --remaining;
        bool attack = b.us() != defender;
        if (attack && libs == 1) {
            int cap = b.liberty(g);
            if (!b.permissible(cap,history)) return 0;
            if (b.shape(cap).empty || b.shape(cap).ours || b.size[g]>1) return 1;
            return 0;
        }
        int moves[24], n = 0;
        b.air[g].each([&](int p) { moves[n++] = p; });
        if (n == 2) {
            auto space = [&](int p) {
                const Pattern& s = b.shape(p);
                return 3*s.empty + (attack ? s.theirs : s.ours);
            };
            if (space(moves[1]) > space(moves[0])) std::swap(moves[0],moves[1]);
        }
        if (!attack) {
            int q = anchor;
            do {
                for (int d : dirs) {
                    int r = q+d, enemy = b.id[r];
                    if (n >= 24 || b.color[r] != 3-defender || b.num[enemy] != 1) continue;
                    int cap = b.liberty(enemy);
                    if (std::find(moves,moves+n,cap) == moves+n) moves[n++] = cap;
                }
                q = b.next[q];
            } while (q != anchor);
        }
        int answer = attack ? -1 : 1;
        for (int i = 0; i < n; ++i) {
            int p = moves[i];
            if (!b.permissible(p,history)) continue;
            SimBoard child = b;
            child.play(p,history);
            int result = read(child,anchor,defender,depth+1);
            if ((attack && result==1) || (!attack && result==-1)) return result;
            if (result == 0) answer = 0;
        }
        return answer;
    }
};

inline float tactical_value(const SimBoard& b, History& h, int p, const Shape& a, int depth) {
    int s = b.us();
    float v = 0;
    if (a.capture && !a.save && !a.attack && a.opposing == 1 && a.room <= 1 &&
        a.liberties >= 3 && a.capture <= 4)
        v -= 1.70f;
    if (depth > 2 || (depth && b.last && geo.dist[b.last][p] > 7)) return v;
    bool endangered = (a.liberties==2 && a.mass>=2) ||
                      (a.capture && a.liberties<=2 && (a.mass>=2 || a.capture>=2));
    if (!endangered && !a.attack) return v;
    SimBoard child = b;
    child.play(p,h);
    if (endangered && child.num[child.id[p]] <= 2) {
        Ladder l{h,depth ? 24 : 95};
        int lost = l.read(child,p,s,0);
        if (lost==1) v -= 3.6f + 0.8f*capped_log(a.mass) + (a.save ? 1.7f : 0);
    }
    if (a.attack) {
        int seen[4], n = 0;
        for (int d : dirs) {
            int q = p+d, g = child.id[q];
            if (child.color[q] != 3-s || child.num[g]!=1 ||
                std::find(seen,seen+n,g)!=seen+n) continue;
            seen[n++] = g;
            Ladder l{h,depth ? 24 : 100};
            int result = l.read(child,q,3-s,0);
            if (result == 1) v += 1.55f + 0.60f*capped_log(child.size[g]);
            if (result == -1) v -= 0.92f;
        }
    }
    return v;
}

struct NetReader {
    History& history;
    int available, visited=0;
    struct Move { int p; float priority; };
    int moves(const SimBoard& b, int anchor, int defender, Move list[24], bool& overflow) const {
        int g=b.id[anchor], n=0;
        bool attack=b.us()!=defender;
        auto add=[&](int p,float priority) {
            if (!p || b.color[p]) return;
            for (int j=0; j<n; ++j) if (list[j].p==p) {
                list[j].priority=std::max(list[j].priority,priority); return;
            }
            if (n==24) { overflow=true; return; }
            list[n++]={p,priority};
        };
        b.air[g].each([&](int p) {
            const auto& pat=b.shape(p);
            int support=attack?pat.theirs:pat.ours;
            add(p,8.0f+1.6f*pat.empty+0.7f*support);
            if (attack && b.num[g]>=2) for (int d : dirs) {
                int q=p+d;
                if (b.color[q] || b.air[g].has(q)) continue;
                int adjacent=0;
                for (int dd : dirs) adjacent+=b.air[g].has(q+dd);
                if (adjacent>=2 || (pat.empty>=3 && adjacent && b.shape(q).ours>=1))
                    add(q,3.1f*adjacent+1.0f*b.shape(q).ours);
            }
        });
        int q=anchor;
        do {
            for (int d : dirs) {
                int p=q+d, near=b.id[p];
                if (b.color[p]!=3-defender || b.num[near]>2) continue;
                if (b.num[near]==1) add(b.liberty(near),16.0f+std::min(4,int(b.size[near])));
                else if (!attack && b.size[near]>=2) b.air[near].each([&](int r){ add(r,4.0f); });
            }
            q=b.next[q];
        } while(q!=anchor);
        std::sort(list,list+n,[](const Move& a,const Move& c){ return a.priority>c.priority; });
        return n;
    }
    int read(const SimBoard& b,int anchor,int defender,int depth) {
        if (visited>=available || b.ply>=limit || depth>=14) return 0;
        ++visited;
        if (b.color[anchor]!=defender) return 1;
        int g=b.id[anchor], libs=b.num[g];
        if (libs>=5) return -1;
        bool attack=b.us()!=defender;
        if (attack && libs==1) {
            int p=b.liberty(g);
            if (!b.permissible(p,history)) return 0;
            SimBoard child=b; child.play(p,history);
            int capturer=child.id[p];
            if (child.num[capturer]==1) {
                int recapture=child.liberty(capturer);
                if (child.size[capturer]>=b.size[g] || !child.permissible(recapture,history)) return 0;
            }
            return 1;
        }
        bool overflow=false;
        Move list[24];
        int n=moves(b,anchor,defender,list,overflow);
        int result=overflow?0:(attack?-1:1);
        for (int k=0; k<n; ++k) {
            if (visited>=available) return 0;
            int p=list[k].p;
            if (!b.permissible(p,history)) continue;
            SimBoard child=b; child.play(p,history);
            int value=read(child,anchor,defender,depth+1);
            if (value==(attack?1:-1)) return value;
            if (!value) result=0;
        }
        return result;
    }
};

struct TacticalMap {
    float value[extent]{};
    int build(const SimBoard& b, History& h, int allowance) {
        std::fill_n(value,extent,0.0f);
        if (allowance<30 || b.ply+2>=limit) return 0;
        std::vector<std::pair<float,int>> groups;
        for (int i=0; i<361; ++i) {
            int g=point(i);
            if (b.id[g]!=g || b.num[g]<2 || b.num[g]>4 || b.size[g]<2) continue;
            float priority=1.55f*capped_log(b.size[g])-0.72f*b.num[g]
                         + (b.last && geo.dist[b.last][g]<=8 ? 1.25f : 0.0f);
            groups.emplace_back(priority,g);
        }
        int m=std::min(int(groups.size()),5);
        std::partial_sort(groups.begin(),groups.begin()+m,groups.end(),std::greater<std::pair<float,int>>());
        int used=0;
        for (int k=0; k<m && allowance-used>=20; ++k) {
            int g=groups[k].second, defender=b.color[g], per_group=(allowance-used)/(m-k);
            bool attack=b.us()!=defender;
            NetReader net{h,per_group};
            if (!attack) {
                SimBoard threat=b;
                ++threat.ply; threat.prev=threat.last; threat.last=0;
                int limit=net.available;
                net.available=std::max(8,limit/2);
                int endangered=net.read(threat,g,defender,0);
                net.available=limit;
                if (endangered!=1) { used+=net.visited; continue; }
            }
            bool overflow=false;
            NetReader::Move moves[24];
            int n=net.moves(b,g,defender,moves,overflow);
            int stop=std::min(n,attack?5:8);
            for (int j=0; j<stop && net.visited<per_group; ++j) {
                int p=moves[j].p;
                if (!b.permissible(p,h)) continue;
                SimBoard child=b; child.play(p,h);
                int portion=std::max(4,(per_group-net.visited)/(stop-j));
                net.available=std::min(per_group,net.visited+portion);
                int result=net.read(child,g,defender,1);
                if (result==(attack?1:-1))
                    value[p]+=1.5f+0.91f*capped_log(b.size[g]);
            }
            used+=net.visited;
        }
        return used;
    }
};


struct ClosedFight {
    Bits inside;
    int points[48]{}, count=0, anchor=0, defender=0, room=0, stones=0;
};

struct EyeReader {
    const ClosedFight& fight;
    History& history;
    int limit_nodes, visited=0;
    bool alive(const SimBoard& b,int g) const {
        Bits checked{};
        int eyes=0, queue[48];
        for (int i=0;i<fight.count;++i) {
            int p=fight.points[i];
            if (b.color[p] || checked.has(p)) continue;
            int n=1; bool vital=true;
            checked.put(p); queue[0]=p;
            for(int j=0;j<n;++j) {
                int q=queue[j]; bool contact=false;
                for(int d:dirs) {
                    int r=q+d,c=b.color[r];
                    if (c==3) continue;
                    if (c) {
                        if (b.id[r]!=g) vital=false;
                        else contact=true;
                    } else if (!fight.inside.has(r)) vital=false;
                    else if (!checked.has(r)) { checked.put(r); queue[n++]=r; }
                }
                vital &= contact;
            }
            if (vital && ++eyes==2) return true;
        }
        return false;
    }
    struct Choice { int p; float value; };
    int options(const SimBoard& b,Choice* out) const {
        int n=0,g=b.id[fight.anchor];
        for (int i=0;i<fight.count;++i) {
            int p=fight.points[i];
            if (b.color[p] || !b.permissible(p,history)) continue;
            Shape a=inspect(b,p);
            float priority=1.2f*a.room+2.4f*(g && b.air[g].has(p))
                         +2.1f*capped_log(a.capture)+1.8f*capped_log(a.save);
            if (a.liberties<=1 && !a.capture) priority-=2;
            out[n++]={p,priority};
        }
        std::sort(out,out+n,[](const auto& a,const auto& c){return a.value>c.value;});
        out[n++]={0,-8};
        return n;
    }
    int read(const SimBoard& b,int depth,int passes) {
        if (visited>=limit_nodes || b.ply>=limit || depth>=20) return 0;
        ++visited;
        int target=fight.anchor, c=fight.defender;
        if (b.color[target]!=c) return 1;
        int g=b.id[target];
        if (passes>=2 || b.passes>=2 || alive(b,g)) return -1;
        bool escaped=false;
        b.air[g].each([&](int p){ escaped|=!fight.inside.has(p); });
        if (escaped) return -1;
        bool attack=b.us()!=c;
        if (attack && b.num[g]==1) {
            int p=b.liberty(g);
            if (!b.permissible(p,history)) return 0;
            SimBoard child=b; child.play(p,history);
            if (child.num[child.id[p]]==1 && child.size[child.id[p]]>=b.size[g]) return 0;
            return 1;
        }
        Choice options_here[49];
        int n=options(b,options_here), result=attack?-1:1;
        for (int j=0;j<n;++j) {
            if (visited>=limit_nodes) return 0;
            int p=options_here[j].p;
            SimBoard child=b;
            child.play(p,history);
            int v=read(child,depth+1,p?0:passes+1);
            if (v==(attack?1:-1)) return v;
            if (!v) result=0;
        }
        return result;
    }
};

struct LifeMap {
    float value[extent]{};
    int cleanup=0;
    void races(const SimBoard& b,Zones& zones,const EyeProof& proof) {
        std::vector<std::pair<int,int>> pairs;
        for (int i=0;i<361;++i) {
            int p=point(i),c=b.color[p];
            if (!c || b.num[b.id[p]]>8) continue;
            for (int d : {1,stride}) {
                int q=p+d;
                if (b.color[q]!=3-c || b.num[b.id[q]]>8) continue;
                int ours=c==b.us()?b.id[p]:b.id[q], foe=c==b.us()?b.id[q]:b.id[p];
                pairs.emplace_back(ours,foe);
            }
        }
        std::sort(pairs.begin(),pairs.end());
        pairs.erase(std::unique(pairs.begin(),pairs.end()),pairs.end());
        for (auto [ours,foe] : pairs) {
            if (std::min(b.size[ours],b.size[foe])<2 || proof.alive.has(ours) || proof.alive.has(foe))
                continue;
            if (zones.eyes[zones.group(ours)]>=2 || zones.eyes[zones.group(foe)]>=2) continue;
            Bits common=b.air[ours];
            for (int j=0;j<8;++j) common.w[j]&=b.air[foe].w[j];
            int shared=common.count(), a=b.num[ours]-shared, e=b.num[foe]-shared;
            if ((!shared && std::max(a,e)>5) || std::abs(a-e)>4) continue;
            float urgency=0.46f+0.34f*capped_log(std::min(b.size[ours],b.size[foe]));
            if (std::abs(a-e)<=1) urgency+=0.63f;
            b.air[foe].each([&](int p) {
                if (common.has(p) && e>=1 && b.num[foe]>=3)
                    value[p]=std::min(value[p],-0.60f*urgency);
                else value[p]=std::max(value[p],urgency);
            });
            b.air[ours].each([&](int p) {
                Shape shape=inspect(b,p);
                if (shape.liberties>=b.num[ours]+2 || (shape.groups>=2 && shape.liberties>=4))
                    value[p]=std::max(value[p],urgency+0.45f);
            });
        }
    }
    int build(const SimBoard& b,History& h,int budget) {
        std::fill_n(value,extent,0.0f); cleanup=0;
        if (b.occupied<55 || b.ply+2>=limit) return 0;
        Zones zones(b);
        EyeProof proof; proof.build(b,zones);
        races(b,zones,proof);
        if (budget<30) return 0;
        std::vector<ClosedFight> fights;
        for (int c=1;c<=2;++c) {
            Bits seen{};
            for (int i=0;i<361;++i) {
                int first=point(i);
                if (b.color[first]!=c || seen.has(first)) continue;
                int queue[361], n=1, room=0, anchor=first, mass=0;
                Bits border{};
                seen.put(first); queue[0]=first;
                for (int j=0;j<n;++j) {
                    int q=queue[j];
                    if (!b.color[q]) ++room;
                    else {
                        int g=b.id[q];
                        if (b.size[g]>b.size[b.id[anchor]]) anchor=q;
                        ++mass;
                    }
                    for(int d:dirs) {
                        int p=q+d, color=b.color[p];
                        if (color==3) continue;
                        if (color==3-c) border.put(b.id[p]);
                        else if (!seen.has(p)) { seen.put(p); queue[n++]=p; }
                    }
                }
                if (n>48 || room>10 || mass<2 || proof.alive.has(b.id[anchor])) continue;
                ClosedFight f;
                f.anchor=anchor; f.defender=c; f.room=room; f.count=n; f.stones=mass;
                for (int j=0;j<n;++j) { f.points[j]=queue[j]; f.inside.put(queue[j]); }
                bool sealed=true;
                border.each([&](int g) {
                    if (proof.alive.has(g)) return;
                    int external=0;
                    b.air[g].each([&](int p){external+=!f.inside.has(p);});
                    if (external<3) sealed=false;
                });
                if (sealed) fights.push_back(f);
            }
        }
        std::sort(fights.begin(),fights.end(),[](const auto& a,const auto& c){
            return a.stones*(c.room+1)>c.stones*(a.room+1);
        });
        int used=0, limit_fights=std::min(3,int(fights.size()));
        for (int j=0;j<limit_fights && budget-used>=24;++j) {
            const auto& f=fights[j];
            bool attack=b.us()!=f.defender;
            int allowance=(budget-used)/(limit_fights-j);
            EyeReader reader{f,h,allowance};
            if (!attack) {
                SimBoard offered=b; ++offered.ply; offered.last=0; offered.passes=0;
                reader.limit_nodes=allowance/2;
                int lost=reader.read(offered,0,0);
                reader.limit_nodes=allowance;
                if (lost!=1) { used+=reader.visited; continue; }
            }
            EyeReader::Choice choices[49];
            int n=reader.options(b,choices);
            for (int k=0;k<n && reader.visited<allowance;++k) {
                int p=choices[k].p;
                if (!p) continue;
                SimBoard child=b; child.play(p,h);
                int portion=std::max(5,(allowance-reader.visited)/std::max(1,n-k-1));
                reader.limit_nodes=std::min(allowance,reader.visited+portion);
                int v=reader.read(child,1,0);
                if (v!=(attack?1:-1)) continue;
                value[p]+=2.0f+0.88f*capped_log(f.stones);
                if (attack && b.passes && !cleanup) cleanup=p;
            }
            used+=reader.visited;
        }
        return used;
    }
};


struct ArmyAnalysis {
    uint16_t root[extent]{}, mass[extent]{}, eyes[extent]{}, half[extent]{}, soft[extent]{};
    uint8_t running[extent]{}, support[extent]{}, enclosed[extent]{};
    Bits liberties[extent];
    float danger[extent]{}, make_eye[extent]{}, block_eye[extent]{}, restrict_run[extent]{};
    int find(int g) {
        while(root[g]!=g) {root[g]=root[root[g]];g=root[g];}
        return g;
    }
    void link(int a,int b) { a=find(a); b=find(b); if (a!=b) root[b]=a; }
    template<class F> void neighbours(const SimBoard& b,int p,int color,F f) {
        int seen[4], n=0;
        for(int d:dirs) {
            int q=p+d;
            if(b.color[q]!=color) continue;
            int g=find(b.id[q]);
            if(std::find(seen,seen+n,g)!=seen+n) continue;
            seen[n++]=g; f(g);
        }
    }
    explicit ArmyAnalysis(const SimBoard& b,const EyeProof& proof) {
        for (int g=0;g<extent;++g) root[g]=g;
        Bits once[extent];
        for (int i=0;i<361-b.occupied;++i) {
            int p=b.empty[i];
            for (int color=1;color<=2;++color) {
                int groups[4], n=0;
                for(int d:dirs) {
                    int q=p+d,g=b.id[q];
                    if(b.color[q]==color && b.num[g]>=2 && std::find(groups,groups+n,g)==groups+n)
                        groups[n++]=g;
                }
                if(n<2)continue;
                auto shape=patterns.table[2-color][b.pattern[p]];
                bool narrow=shape.empty<=1 && !shape.ours;
                for(int d:dirs) if(b.color[p+d]==color && b.num[b.id[p+d]]==1) narrow=false;
                for(int a=0;a<n;++a) for(int z=a+1;z<n;++z) {
                    int lo=std::min(groups[a],groups[z]),hi=std::max(groups[a],groups[z]);
                    if(narrow || once[lo].has(hi)) link(lo,hi);
                    else once[lo].put(hi);
                }
            }
        }
        for(int i=0;i<361;++i) {
            int g=point(i);
            if (b.id[g]!=g) continue;
            int a=find(g);
            mass[a]+=b.size[g];
            liberties[a]|=b.air[g];
            if(proof.alive.has(g)) enclosed[a]=1;
        }
        for(int i=0;i<361-b.occupied;++i) {
            int p=b.empty[i];
            for (int c=1;c<=2;++c) {
                auto pat=patterns.table[c-1][b.pattern[p]];
                int groups[4],n=0;
                neighbours(b,p,c,[&](int g){groups[n++]=g;});
                for(int j=0;j<n;++j) {
                    int g=groups[j];
                    if(n>=2) support[g]=std::min(24,int(support[g])+1);
                    if(pat.empty>=2 && pat.theirs<=1) running[g]=std::min(24,int(running[g])+1);
                    if(n!=1 || pat.theirs)continue;
                    if(pat.eye) ++eyes[g];
                    else if(pat.empty==1 && pat.ours>=1 && pat.diagonals>=1) ++half[g];
                    else if(pat.empty==2 && pat.diagonals>=2) ++soft[g];
                }
            }
        }
        for(int i=0;i<361;++i) {
            int g=point(i); if(!mass[g])continue;
            float safety=0.89f*std::min(2,int(eyes[g]))+0.32f*std::min(3,int(half[g]))
                        +0.11f*std::min(4,int(soft[g]))+0.14f*std::min(6,int(running[g]))
                        +0.09f*std::min(9,liberties[g].count())+0.15f*std::min(3,int(support[g]));
            danger[g]=(enclosed[g] || eyes[g]>=2)?0.0f:
                std::clamp((2.35f-safety)/1.95f,0.0f,1.0f)*(0.58f+0.48f*capped_log(mass[g]));
        }
        for(int i=0;i<361-b.occupied;++i) {
            int p=b.empty[i];
            for(int c=1;c<=2;++c) {
                auto pat=patterns.table[c-1][b.pattern[p]];
                if (!pat.ours)continue;
                int sole=0;
                if(pat.empty==1 && !pat.theirs) for(int d:dirs) if(!b.color[p+d]) sole=p+d;
                neighbours(b,p,c,[&](int g){
                    if(!danger[g])return;
                    if(sole && pat.diagonals>=1) {
                        float w=danger[g]*(eyes[g]?1.48f:0.96f);
                        float& v=c==b.us()?make_eye[sole]:block_eye[sole];
                        v=std::max(v,w);
                    }
                    if(c!=b.us() && running[g]<=2 && pat.empty>=2 && mass[g]>=3)
                        for(int d:dirs) if(!b.color[p+d])
                            restrict_run[p+d]=std::max(restrict_run[p+d],danger[g]*0.53f);
                });
            }
        }
    }
    float value(const SimBoard& b,int p,const Shape& a) {
        int s=b.us();
        float v=make_eye[p]+block_eye[p];
        if(a.liberties>=2 && (a.groups || a.diagonal)) v+=restrict_run[p];
        int own[4],enemy[4],n=0,m=0;
        neighbours(b,p,s,[&](int g){own[n++]=g;});
        neighbours(b,p,3-s,[&](int g){enemy[m++]=g;});
        if(a.liberties>=3 && n>=2) {
            float risk=0; bool strong=false;
            for(int j=0;j<n;++j) { risk=std::max(risk,danger[own[j]]);strong|=danger[own[j]]<0.40f; }
            v+=risk*(strong?1.65f:0.95f);
        }
        if(a.liberties>=2 && m>=2 && (n || a.diagonal))
            for(int j=0;j<m;++j) v+=0.45f*danger[enemy[j]];
        if(n==1 && danger[own[0]]>0.4f && a.liberties>=4 && a.room>=2 && a.enemies<=1)
            v+=std::min(1.0f,0.46f*danger[own[0]]);
        if(m==1 && danger[enemy[0]]<0.2f && a.liberties<=2 && !a.capture)
            v-=1.2f;
        if(a.groups>=2 && n==1 && !a.save && !a.defend && !a.attack) v-=0.6f;
        return v;
    }
};

struct Settings {
    static constexpr float army_scale = 1.2f;
    static constexpr int eye_budget = 300;
    static constexpr float eye_scale = 1.15f;
    static constexpr int simulation_scale = 546000;
    static constexpr int simulation_overhead = 120;
    static constexpr int guided_playout = 35, guided_depth = 48;
    static constexpr float learned_win = 0.38f;
    static constexpr int net_budget = 225;
    static constexpr float net_scale = 1.0f;
    static constexpr float context_rave = 0.68f, shared_rave = 0.55f, margin_bonus = 0.045f;
    static constexpr int rave_horizon = 76;
    static constexpr float open_space = 1.25f, minimax_prior = 0.95f;
    static constexpr int tournament = 37;
    static constexpr float strategic_scale = 1.0f, static_prior = 0.80f;
    static constexpr int reply_memory = 48, root_policy = 22;
    static constexpr float control_gain = 0.065f, decision_gain = 3.5f;
    static constexpr int adaptive_rollouts = 1;
    static constexpr int short_percent = 52, short_base = 24, short_divisor = 7;
    static constexpr float zone_scale = 1.0f;
    static constexpr float criticality = 0.55f;
    static constexpr float ownership_prior = 0.095f;
    static constexpr float reading_scale = 1.0f;
    static constexpr float dynamic_komi = 0.65f;
    static constexpr int global_choice = 64;
    static constexpr int local_reply = 84;
    static constexpr int local_pressure = 27;
    static constexpr float exploration = 0.85f;
    static constexpr float bias = 0.055f;
    static constexpr float rave_equiv = 220.0f;
    static constexpr float policy_scale = 0.53f;
    static constexpr float learned_scale = 0.90f;
    static constexpr int expand_after = 5;
};


struct ReplyMemory {
    struct Entry { uint16_t reply = 0, pattern = 0; };
    Entry entries[2][extent]{};
    int pick(const SimBoard& b, const History& h) const {
        const Entry& m = entries[b.us()-1][b.last];
        int p=m.reply;
        if (p && !b.color[p] && b.pattern[p]==m.pattern && b.sensible(p,h)) return p;
        return 0;
    }
    struct Observation { uint16_t last, move, pattern; uint8_t side; };
    void update(const Observation* log, int n, int winner, const uint8_t* owners) {
        for (int i=n-1; i>=0; --i) {
            const auto& v=log[i];
            auto& e=entries[v.side-1][v.last];
            if (winner==v.side && owners[v.move]==v.side) e={v.move,v.pattern};
            else if (e.reply==v.move && e.pattern==v.pattern) e.reply=0;
        }
    }
};

struct RootMoves {
    struct Option { int move, cumulative; };
    std::array<std::vector<Option>,2> options;
    void build(const SimBoard& start, const History& h, const Model& model) {
        SimBoard b=start;
        for (int k=0; k<2; ++k) {
            int s=b.us();
            Surroundings env(b);
            Zones zones(b);
            OpenSpace space(b,env,0);
            std::vector<std::pair<float,int>> ranks;
            for (int i=0; i<361-b.occupied; ++i) {
                int p=b.empty[i];
                if (!b.sensible(p,h)) continue;
                Shape a=inspect(b,p);
                float v=move_value(b,env,p,a)+0.8f*zones.value(b,p,a)
                       +Settings::open_space*space.gain[p]+exchange_cost(b,env,p,a);
                if (model.active()) v+=model.evaluate(Features(b,env,p,a));
                ranks.emplace_back(v,p);
            }
            int count=std::min(36,int(ranks.size()));
            std::partial_sort(ranks.begin(),ranks.begin()+count,ranks.end(),
                              [](const auto& x,const auto& y) { return x.first>y.first; });
            auto& out=options[s-1];
            out.clear();
            int sum=0;
            for (int i=0; i<count; ++i) {
                sum+=std::max(1,int(50*std::exp(0.42f*(ranks[i].first-ranks.front().first))));
                out.push_back({ranks[i].second,sum});
            }
            ++b.ply;
            b.prev=b.last;
            b.last=0;
        }
    }
    int pick(const SimBoard& b, const History& h, Random& rng) const {
        const auto& list=options[b.us()-1];
        if (list.empty()) return 0;
        int t=rng.index(list.back().cumulative);
        auto it=std::upper_bound(list.begin(),list.end(),t,
            [](int x,const Option& option) { return x<option.cumulative; });
        int p=it->move;
        return b.sensible(p,h) ? p : 0;
    }
};

struct Rollout {
    const Model& model;
    ReplyMemory& memory;
    const RootMoves& root_moves;
    int start;
    Random& rng;
    const History& h;
    bool chance(int percent) { return int(rng.draw()>>16) < (65536*percent)/100; }
    int countercapture(const SimBoard& b, int g) {
        int q = g, cap = 0, value = 0, s = b.us();
        int steps = std::min(18,int(b.size[g]));
        for (int i = 0; i < steps; ++i) {
            for (int d : dirs) {
                int r = q+d, enemy = b.id[r];
                if (b.color[r] != 3-s || b.num[enemy] != 1 || b.size[enemy] <= value)
                    continue;
                int p = b.liberty(enemy);
                if (b.sensible(p,h)) { cap = p; value = b.size[enemy]; }
            }
            q = b.next[q];
        }
        return cap;
    }
    int urgent(const SimBoard& b) {
        int last = b.last;
        if (!last) return 0;
        int g = b.id[last];
        if (b.num[g] == 1) {
            int p = b.liberty(g);
            if (b.sensible(p,h)) return p;
        }
        int save = 0, most = 0;
        for (int d : dirs) {
            int q = last+d, own = b.id[q];
            if (b.color[q] == b.us() && b.num[own] == 1 && b.size[own] > most) {
                most = b.size[own];
                save = own;
            }
        }
        if (save && (most > 1 || chance(83))) {
            int p = countercapture(b,save);
            if (p) return p;
            p = b.liberty(save);
            if (b.sensible(p,h)) return p;
        }
        if (b.num[g] == 2 && chance(Settings::local_pressure)) {
            int best = 0, quality = -1, other = 0;
            b.air[g].each([&](int p) {
                const Pattern& shape = b.shape(p);
                int v = 2*shape.empty + shape.theirs + (rng.draw()&1);
                if (v > quality) { other = best; quality = v; best = p; }
                else other = p;
            });
            if (other && b.shape(other).empty <= 2 && b.sensible(best,h)) return best;
        }
        return 0;
    }
    int reply(const SimBoard& b, int last) {
        if (!last) return 0;
        int moves[8], weights[8], n = 0, total = 0;
        for (int k = 0; k < 8; ++k) {
            int p = last+ring[k];
            if (b.color[p]) continue;
            int w = b.shape(p).reply;
            if (model.active()) {
                int gamma=model.rollout_weight(b.us(),b.pattern[p],b.occupied);
                w=w*(gamma+20)/42 + (b.shape(p).theirs ? std::max(0,gamma-32)/3 : 0);
            }
            if (!w) continue;
            total += w;
            moves[n] = p;
            weights[n++] = w;
        }
        for (int retry = 0; retry < 2 && n; ++retry) {
            int cut = rng.index(total), j = 0;
            while (cut >= weights[j]) cut -= weights[j++];
            int p = moves[j];
            if (b.sensible(p,h)) return p;
            total -= weights[j];
            weights[j] = weights[n-1];
            moves[j] = moves[--n];
        }
        return 0;
    }
    int global_weight(const SimBoard& b, int p) const {
        const Pattern& pat = b.shape(p);
        int s = b.us(), line = geo.loc[p]/10;
        int w = 21 + pat.reply/3;
        if (model.active()) w = model.rollout_weight(s,b.pattern[p],b.occupied);
        if (line == 0 && pat.empty>=2 && (!pat.ours || !pat.theirs)) w = (w+3)/4;
        if (line == 1 && pat.empty>=2 && (!pat.ours || !pat.theirs)) w = (w+1)/2;
        if (b.occupied < 90 && pat.empty == 4 && (line == 2 || line == 3))
            w += (geo.loc[p]%10 <= 5 ? 27 : 14);
        if (pat.ours || pat.theirs) for (int d : dirs) {
            int q = p+d, g = b.id[q];
            if (!g) continue;
            if (b.num[g] == 1) w += 48 + 8*std::min(5,int(b.size[g]));
            if (b.num[g] == 2 && b.color[q]!=s) w += 12;
        }
        return w;
    }
    int guided(const SimBoard& b,int n) {
        int moves[5], weights[5], used=0, total=0;
        for (int j=0;j<5;++j) {
            int p=b.empty[rng.index(n)];
            if (!b.sensible(p,h)) continue;
            Shape a=inspect(b,p);
            int own=a.friends?1:(a.diagonal?2:7), enemy=a.enemies?1:(a.enemy_diagonal?2:7);
            if (own>2 || enemy>2) for (int d : dirs) {
                int c=b.color[p+2*d];
                if (c==b.us()) own=std::min(own,2);
                else if (c==3-b.us()) enemy=std::min(enemy,2);
            }
            float value=move_value_dist(b,p,a,own,enemy);
            if (b.occupied<120 && own>=4 && enemy>=4 && geo.loc[p]/10>=2 && geo.loc[p]/10<=4)
                value+=2.0f;
            if (a.capture==1 && !a.save && a.room<=1) value-=1.45f;
            if (model.active()) {
                int shape=canonical.code[b.us()-1][b.pattern[p]];
                value+=Model::policy_fraction(b.occupied)*0.65f*model.adjustment[shape];
                if (model.policy_forest.ready) value+=Model::policy_fraction(b.occupied)*1.55f*model.policy_forest.predict(
                    Features::local_input(b,p,a,own,enemy));
            }
            static const auto weights_by_value=[] {
                std::array<uint16_t,161> table{};
                for (int i=0;i<=160;++i) table[i]=uint16_t(std::max(1,int(25*std::exp((i-64)*0.064f))));
                return table;
            }();
            int w=weights_by_value[std::clamp(int(64+8*value),0,160)];
            total+=w; moves[used]=p; weights[used++]=w;
        }
        if (!used) return 0;
        int rank=rng.index(total), j=0;
        while (rank>=weights[j]) rank-=weights[j++];
        return moves[j];
    }
    int pick(const SimBoard& b) {
        if (b.vital_reply && b.sensible(b.vital_reply,h)) return b.vital_reply;
        int p = urgent(b);
        if (p) return p;
        if (b.last && chance(Settings::reply_memory)) {
            p=memory.pick(b,h);
            if (p) return p;
        }
        int local=Settings::local_reply;
        if (b.occupied<115 && b.ply-start<Settings::guided_depth && b.last && b.num[b.id[b.last]]>=4)
            local=std::max(32,local-20);
        if (chance(local)) {
            p = reply(b,b.last);
            if (p) return p;
        }
        if (b.ply-start<45 && chance(Settings::root_policy)) {
            p=root_moves.pick(b,h,rng);
            if (p) return p;
        }
        int n = 361-b.occupied;
        if (!n) return 0;
        if (b.ply-start<Settings::guided_depth && chance(Settings::guided_playout)) {
            p=guided(b,n); if (p) return p;
        }
        for (int i = 0; i < 11; ++i) {
            p = b.empty[rng.index(n)];
            if (!b.sensible(p,h)) continue;
            if (!chance(Settings::global_choice)) return p;
            int q = b.empty[rng.index(n)];
            if (q == p || !b.sensible(q,h)) return p;
            int w = global_weight(b,p), u = global_weight(b,q);
            return rng.index(w+u) < w ? p : q;
        }
        // Finish the remaining dame and captures even when almost all empty points are eyes.
        int start = rng.index(n);
        for (int i = 0; i < n; ++i) {
            p = b.empty[start];
            if (++start == n) start = 0;
            if (b.sensible(p,h)) return p;
        }
        return 0;
    }
};

struct Trace {
    int16_t first[extent]{};
    uint16_t shape[extent]{}, moves[361];
    int n=0;
    void add(int p, int step, int s, uint16_t code) {
        if (p && !first[p]) {
            first[p]=int16_t(s==1?step:-step);
            shape[p]=code;
            moves[n++]=p;
        }
    }
};

struct EarlierMoves {
    uint16_t root_pattern[extent]{};
    float weight[2][extent]{}, reward[2][extent]{};
    float average=0; int n=0;
    void update(const Trace& trace,float black) {
        ++n; average+=black;
        for (int j=0; j<trace.n; ++j) {
            int p=trace.moves[j], at=trace.first[p], s=at>0 ? 0 : 1;
            float w=std::abs(at)<=48 && trace.shape[p]==root_pattern[p] ? 1.0f : 0.30f;
            weight[s][p]+=w;
            reward[s][p]+=w*(s==0 ? black : 1-black);
        }
    }
};

inline const auto rave_weights=[] {
    std::array<float,go19::limit+2> table{};
    for (int i=0; i<int(table.size()); ++i)
        table[i]=float(Settings::rave_horizon)/(Settings::rave_horizon+i);
    return table;
}();

struct Edge {
    int move, child = -1, count = 0;
    uint16_t code=0;
    float prior, shape_bias, sum = 0, amaf_sum = 0, amaf_weight = 0;
    float ownership = 0, joint = 0, selected_ownership = 0, margin = 0;
    Edge(int p, float pi, float bias) : move(p), prior(pi), shape_bias(bias) {}
};
struct Node {
    std::vector<Edge> children;
    int count = 0, evaluated = 0;
    float sum = 0, area_sum = 0;
};

struct Player {
    const Model& model;
    Random random;
    ReplyMemory memory;
    TacticalMap tactics;
    LifeMap life;
    EarlierMoves earlier;
    RootMoves root_moves;
    std::vector<Node> nodes;
    History history{};
    int root = 0, allocated_edges = 0, probes = 0, probe_limit = 0;
    float target = komi;
    explicit Player(const Model& m, uint64_t seed) : model(m), random(seed) { clear(); }
    void clear() {
        nodes.clear();
        nodes.emplace_back();
        root = allocated_edges = 0;
    }
    void advance(int p) {
        for (const Edge& e : nodes[root].children) if (e.move == p && e.child >= 0) {
            root = e.child;
            if (allocated_edges > 550000) compact();
            return;
        }
        clear();
    }
    void compact() {
        std::vector<Node> kept;
        kept.push_back(std::move(nodes[root]));
        for (size_t i = 0; i < kept.size(); ++i) {
            for (size_t j = 0; j < kept[i].children.size(); ++j) {
                int child = kept[i].children[j].child;
                if (child < 0) continue;
                kept[i].children[j].child = int(kept.size());
                kept.push_back(std::move(nodes[child]));
            }
        }
        nodes.swap(kept);
        root = allocated_edges = 0;
        for (const Node& node : nodes) allocated_edges += int(node.children.size());
    }
    int replies(const SimBoard& b, int* moves, int limit) {
        Surroundings env(b);
        int occupied=0;
        float priority[12];
        for (int i=0; i<361-b.occupied; ++i) {
            int p=b.empty[i];
            if (!b.permissible(p,history)) continue;
            Shape a=inspect(b,p);
            if ((a.eye && !a.save) || (a.liberties<=1 && !a.capture)) continue;
            float value=move_value(b,env,p,a)+exchange_cost(b,env,p,a);
            if (model.active()) value+=0.8f*model.evaluate(Features(b,env,p,a));
            if (b.last && geo.dist[b.last][p]<=5 && (a.attack || a.save || a.capture))
                value+=0.85f;
            if (occupied==limit && value<=priority[occupied-1]) continue;
            int pos=std::min(occupied,limit-1);
            while (pos>0 && priority[pos-1]<value) {
                moves[pos]=moves[pos-1]; priority[pos]=priority[pos-1]; --pos;
            }
            moves[pos]=p; priority[pos]=value;
            occupied=std::min(limit,occupied+1);
        }
        return occupied;
    }
    void refine_root(const SimBoard& b, std::vector<Edge>& edges, float& maximum) {
        if (edges.size()<2 || probe_limit<4) return;
        std::vector<int> order(edges.size());
        for (int j=0; j<int(order.size()); ++j) order[j]=j;
        int count=std::min({42,int(order.size()),probe_limit});
        std::partial_sort(order.begin(),order.begin()+count,order.end(),
            [&](int a,int c) { return edges[a].prior>edges[c].prior; });
        uint8_t owners[extent];
        float score[42], average=0, exchange[42]{}, exchange_mean=0;
        int sign=b.us()==1?1:-1, checked=0;
        for (int k=0; k<count; ++k) {
            SimBoard child=b;
            child.play(edges[order[k]].move,history);
            score[k]=model.ownership.estimate(child,owners)*sign;
            ++probes;
            average+=score[k];
            if (k>=16 || Settings::minimax_prior<=0 || probes+(count-k)+8>probe_limit ||
                child.ply+2>=limit) continue;
            int choices[8], n=replies(child,choices,6);
            float worst=std::numeric_limits<float>::max();
            int adversary=-1;
            for (int j=0; j<n; ++j) {
                SimBoard reply=child;
                reply.play(choices[j],history);
                float x=model.ownership.estimate(reply,owners)*sign;
                ++probes;
                if (x<worst) { worst=x; adversary=choices[j]; }
            }
            if (adversary<0) worst=score[k];
            float follow=worst;
            if (adversary>=0 && probes+(count-k)+3<=probe_limit) {
                SimBoard reply=child;
                reply.play(adversary,history);
                n=replies(reply,choices,3);
                for (int j=0; j<n; ++j) {
                    SimBoard continuation=reply;
                    continuation.play(choices[j],history);
                    follow=std::max(follow,model.ownership.estimate(continuation,owners)*sign);
                    ++probes;
                }
            }
            exchange[k]=0.58f*worst+0.42f*follow-score[k];
            exchange_mean+=exchange[k];
            ++checked;
        }
        average/=count;
        exchange_mean/=std::max(1,checked);
        for (int k=0; k<count; ++k) {
            float gain=std::clamp((score[k]-average)*0.28f,-2.5f,2.8f);
            edges[order[k]].prior+=Settings::static_prior*gain;
            if (k<checked) edges[order[k]].prior+=Settings::minimax_prior*
                std::clamp((exchange[k]-exchange_mean)*0.32f,-2.7f,2.7f);
        }
        maximum=-100;
        for (const auto& e : edges) maximum=std::max(maximum,e.prior);
    }
    void expand(Node& node, const SimBoard& b, int depth) {
        Surroundings env(b);
        Zones zones(b);
        OpenSpace space(b,env,depth);
        EyeProof proof;
        if (depth<=1) proof.build(b,zones);
        std::optional<ArmyAnalysis> armies;
        if(depth<=1 && b.occupied>=25) armies.emplace(b,proof);
        float maximum = -100.0f, norm = 0;
        auto& edges = node.children;
        edges.reserve(362-b.occupied);
        for (int i = 0; i < 361-b.occupied; ++i) {
            int p = b.empty[i];
            if (!b.permissible(p,history)) continue;
            Shape a = inspect(b,p);
            if (a.eye && !a.save && !(a.groups>=2 && a.defend && !proof.secure.has(zones.region[p]))) continue;
            if (a.liberties <= 1 && !a.capture && a.mass > 1) continue;
            float v = move_value(b,env,p,a) + Settings::reading_scale*tactical_value(b,history,p,a,depth) + Settings::zone_scale*zones.value(b,p,a)
                    + Settings::strategic_scale*strategy(b,env,zones,proof,p,a)
                    + Settings::open_space*(space.gain[p]+exchange_cost(b,env,p,a));
            if (depth==0) v+=Settings::net_scale*tactics.value[p]+Settings::eye_scale*life.value[p];
            if (armies) v+=Settings::army_scale*armies->value(b,p,a);
            if (model.active()) v += Settings::learned_scale*model.evaluate(Features(b,env,p,a));
            if (a.liberties == 1 && !a.capture) v -= 1.2f;
            edges.emplace_back(p,v,0);
            edges.back().code=b.pattern[p];
            maximum = std::max(maximum,v);
        }
        if (depth==0 && Settings::static_prior>0.0f) refine_root(b,edges,maximum);
        float pass = -5.0f;
        if (b.occupied < 150) pass = -20.0f;
        if (b.passes) {
            float lead = (b.area()-komi)*(b.us()==1 ? 1.0f : -1.0f);
            if (lead > 0 && b.occupied > 120) pass = std::max(6.0f,maximum+1.2f);
        }
        maximum = std::max(maximum,pass);
        edges.emplace_back(0,pass,0);
        for (Edge& e : edges) {
            float delta = e.prior-maximum;
            e.shape_bias = std::max(-2.0f,delta*0.27f);
            e.prior = std::exp(Settings::policy_scale*std::max(-30.0f,delta));
            norm += e.prior;
        }
        for (Edge& e : edges) e.prior /= norm;
        allocated_edges += int(edges.size());
    }
    int select(const Node& node, int s, bool is_root) {
        float parent = node.count ? node.sum/node.count : 0.5f;
        float scale = Settings::exploration*std::sqrt(float(node.count+2));
        float inv = 1.0f/(node.evaluated+20);
        float area=node.area_sum/std::max(1,node.count)*(s==1?1.0f:-1.0f);
        float global=earlier.average/std::max(1,earlier.n);
        if (s==2) global=1-global;
        float share=is_root ? 0 : Settings::shared_rave/(1+0.018f*node.count);
        int best = 0;
        float high = -100;
        for (int j = 0; j < int(node.children.size()); ++j) {
            const Edge& e = node.children[j];
            float n = float(e.count), a = e.amaf_weight;
            float rave = (e.amaf_sum+4*parent)/(a+4);
            float direct = (e.sum+1.5f*parent)/(n+1.5f);
            float beta = a / (a + (1+n)*(1+a/Settings::rave_equiv));
            float value = direct + beta*(rave-direct);
            if (e.move) {
                float own = (e.ownership+10)*inv;
                float cov = (e.joint+10*parent)*inv-own*parent;
                value += Settings::control_gain*(e.selected_ownership-n*own)/(n+12.0f);
                value += Settings::criticality*std::max(0.0f,cov);
                value += Settings::ownership_prior*(own*(1-own)-0.25f)/(1+0.05f*n);
            }
            if (share && e.move && e.code==earlier.root_pattern[e.move]) {
                float w=earlier.weight[s-1][e.move];
                value+=share*(earlier.reward[s-1][e.move]-w*global)/(w+20);
            }
            float gain=(e.margin-n*area)/(n+12);
            value+=Settings::margin_bonus*gain/(10+std::abs(gain));
            value += scale*e.prior/(1+n);
            value += Settings::bias*e.shape_bias/(1+0.08f*n);
            if (value > high) { high = value; best = j; }
        }
        return best;
    }
    float outcome(float score) const {
        float x = score-target;
        return 0.5f + 0.11f*(score > komi ? 1 : -1) + 0.09f*(x > 0 ? 1 : -1)
             + 0.30f*x/(std::abs(x)+20.0f);
    }
    void simulate(const SimBoard& start, int root_choice = -1) {
        SimBoard b = start;
        Trace trace;
        int path[64], picks[64], depth = 0, nd = root;
        while (b.passes < 2 && b.ply < limit && depth < 64) {
            if (nodes[nd].children.empty()) {
                if (nodes[nd].count < Settings::expand_after && nd != root) break;
                expand(nodes[nd],b,depth);
            }
            int j = depth==0 && root_choice>=0 ? root_choice : select(nodes[nd],b.us(),nd==root);
            int p = nodes[nd].children[j].move;
            path[depth] = nd;
            picks[depth++] = j;
            trace.add(p,depth,b.us(),b.pattern[p]);
            b.play(p,history);
            int child = nodes[nd].children[j].child;
            if (child < 0) {
                child = int(nodes.size());
                nodes[nd].children[j].child = child;
                nodes.emplace_back();
            }
            nd = child;
        }
        Rollout rollout{model,memory,root_moves,start.ply,random,history};
        ReplyMemory::Observation reply_log[160];
        int recorded=0;
        int stop = std::min(limit, start.ply + 130 + (361-start.occupied)*2);
        int probability=Settings::short_percent;
        if (Settings::adaptive_rollouts && b.occupied>225)
            probability=probability*std::max(0,320-b.occupied)/95;
        bool partial=rollout.chance(probability);
        if (partial) stop = std::min(stop,b.ply+Settings::short_base+(361-b.occupied)/Settings::short_divisor);
        while (b.passes < 2 && b.ply < stop) {
            int p = rollout.pick(b);
            if (!partial && recorded<160 && p && b.last && geo.dist[p][b.last]<=8) {
                reply_log[recorded++]={uint16_t(b.last),uint16_t(p),b.pattern[p],uint8_t(b.us())};
            }
            trace.add(p,b.ply-start.ply+1,b.us(),b.pattern[p]);
            b.play(p,history);
        }
        uint8_t owners[extent];
        float area = (partial && b.passes < 2) ? model.ownership.estimate(b,owners) : float(b.area(owners));
        if (!partial) memory.update(reply_log,recorded,area>target ? 1 : 2,owners);
        float black = outcome(area);
        if (partial && b.passes < 2) {
            float x=area-target, real=area-komi;
            black=0.5f+0.38f*x/(std::abs(x)+12.0f)+0.12f*real/(std::abs(real)+12.0f);
            if (model.ownership.calibration.band(b).samples>=160)
                black+=Settings::learned_win*(model.ownership.calibration.chance(b,area)-black);
        }
        earlier.update(trace,black);
        float v = side(start.ply+depth)==1 ? black : 1-black;
        ++nodes[nd].count;
        nodes[nd].sum += v;
        nodes[nd].area_sum += area;
        int length = std::max(1,b.ply-start.ply);
        float decay = 0.58f/length;
        for (int k = depth-1; k >= 0; --k) {
            v = 1-v;
            Node& node = nodes[path[k]];
            ++node.count;
            ++node.evaluated;
            node.sum += v;
            node.area_sum += area;
            Edge& chosen = node.children[picks[k]];
            ++chosen.count;
            chosen.sum += v;
            chosen.margin+=side(start.ply+k)==1 ? area : -area;
            if (chosen.move) {
                int owner=owners[chosen.move];
                chosen.selected_ownership += owner==0 ? 0.5f : float(owner==side(start.ply+k));
            }
            int sign = side(start.ply+k)==1 ? 1 : -1;
            for (Edge& e : node.children) {
                if (e.move) {
                    int owner = owners[e.move];
                    float mine = owner==0 ? 0.5f : float(owner==side(start.ply+k));
                    e.ownership += mine;
                    e.joint += mine*v;
                }
                int when = sign*trace.first[e.move];
                if (when <= k) continue;
                float weight = (1.0f-decay*(when-k-1))*rave_weights[when-k-1];
                if (e.code!=trace.shape[e.move]) {
                    uint16_t difference=e.code^trace.shape[e.move];
                    weight*=1.0f-Settings::context_rave*((difference&255)?1.0f:0.5f);
                }
                e.amaf_weight += weight;
                e.amaf_sum += weight*v;
            }
        }
    }
    float ranking(const Edge& e, const Node& node) const {
        float base=node.sum/std::max(1,node.count);
        float direct=(e.sum+4*base)/(e.count+4);
        float rave=(e.amaf_sum+12*base)/(e.amaf_weight+12);
        float weight=std::min(0.64f,Settings::rave_equiv/(Settings::rave_equiv+3*e.count));
        float own=(e.ownership+10)/(node.evaluated+20);
        float cov=(e.joint+10*base)/(node.evaluated+20)-own*base;
        return direct+weight*(rave-direct)+0.007f*std::log1p(float(e.count))
             -0.075f/std::sqrt(float(1+e.count))+0.018f*e.shape_bias
             +Settings::criticality*std::max(0.0f,cov);
    }
    int tournament(const SimBoard& start, int runs) {
        auto& edges=nodes[root].children;
        if (edges.size()<=1 || !runs) return -1;
        std::vector<std::pair<float,int>> order;
        for (int j=0; j<int(edges.size()); ++j)
            if (edges[j].count>=2) order.emplace_back(ranking(edges[j],nodes[root]),j);
        int n=std::min(int(order.size()),runs>=240 ? 10 : 6);
        if (n<2) {
            for (int k=0; k<runs; ++k) simulate(start);
            return -1;
        }
        std::partial_sort(order.begin(),order.begin()+n,order.end(),std::greater<std::pair<float,int>>());
        order.resize(n);
        while (n>1 && runs) {
            int levels=0;
            for (int j=n; j>1; j=(j+1)/2) ++levels;
            int step=std::max(1,runs/levels);
            for (int k=0; k<step; ++k) simulate(start,order[k%n].second);
            runs-=step;
            for (auto& item : order) item.first=ranking(nodes[root].children[item.second],nodes[root]);
            std::sort(order.begin(),order.end(),std::greater<std::pair<float,int>>());
            n=(n+1)/2; order.resize(n);
        }
        for (int k=0; k<runs; ++k) simulate(start,order[0].second);
        return nodes[root].children[order[0].second].move;
    }
    int search(const Board& b, const History& h, int budget, task::Counts& out) {
        history = h;
        SimBoard start(b);
        int eye_cost=life.build(start,history,std::min(Settings::eye_budget,std::max(0,budget)/9));
        if (b.passes && b.occupied>=120 && !life.cleanup) {
            float lead=(b.area()-komi)*(b.us()==1?1.0f:-1.0f);
            if (lead>0) {
                uint8_t owners[extent];
                float estimate=(model.ownership.estimate(start,owners)-komi)*(b.us()==1?1.0f:-1.0f);
                if (estimate>1.0f) { out[0]=1; return eye_cost; }
            }
        }
        int net_cost=tactics.build(start,history,std::min(Settings::net_budget,std::max(0,budget)/8));
        int remaining=std::max(0,std::min(3072,budget)-net_cost-eye_cost);
        probes=0; probe_limit=std::min(195,remaining/6);
        memory={};
        earlier={};
        std::memcpy(earlier.root_pattern,start.pattern,sizeof(start.pattern));
        if (Settings::root_policy) root_moves.build(start,history,model);
        if (nodes[root].children.empty()) expand(nodes[root],start,0);
        else {
            Node fresh;
            expand(fresh,start,0);
            int by_point[extent];
            std::fill_n(by_point,extent,-1);
            auto& existing=nodes[root].children;
            for (int i=0; i<int(existing.size()); ++i) by_point[existing[i].move]=i;
            for (Edge& edge : fresh.children) {
                int i=by_point[edge.move];
                if (i<0) continue;
                float prior=edge.prior,bias=edge.shape_bias;
                edge=existing[i];
                edge.prior=prior; edge.shape_bias=bias;
            }
            allocated_edges-=int(existing.size());
            existing.swap(fresh.children);
        }
        int effective_scale=Settings::simulation_scale;
        if (model.ownership.forest.ready) effective_scale=effective_scale*91/100;
        int runs = std::min({remaining-probes,
                    effective_scale/(Settings::simulation_overhead+361-b.occupied)});
        int competition=(runs>=240 && nodes[root].children.size()>1) ? runs*Settings::tournament/100 : 0;
        target = komi;
        for (int k = 0; k < runs-competition; ++k) {
            if ((k==0 || k==32) && nodes[root].count>=24) {
                float average = nodes[root].area_sum/nodes[root].count;
                target = komi+Settings::dynamic_komi*std::clamp(average-komi,-80.0f,80.0f);
            }
            simulate(start);
        }
        int champion=competition ? tournament(start,competition) : -1;
        const auto& edges = nodes[root].children;
        int best = -1, total = 0;
        for (int j = 0; j < int(edges.size()); ++j) {
            const Edge& e = edges[j];
            if (!b.legal(e.move,h)) continue;
            if (e.count) {
                float parent=nodes[root].sum/std::max(1,nodes[root].count);
                float q=(e.sum+8*parent)/(e.count+8);
                float factor=std::exp(Settings::decision_gain*std::clamp(q-parent,-0.20f,0.20f));
                out[e.move]=std::max(1,int(16.0f*e.count*factor));
                total+=e.count;
            }
            if (best < 0 || e.prior > edges[best].prior) best = j;
        }
        if (best >= 0 && !total) out[edges[best].move] = 1;
        if (best < 0) out[0] = 1;
        if (champion>=0 && b.legal(champion,h))
            out[champion]=std::max(out[champion],*std::max_element(out.begin(),out.end())+1);
        return runs+probes+net_cost+eye_cost;
    }
};
}
