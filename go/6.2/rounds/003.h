#pragma once
#include "api.h"
#include <cmath>
#include <cstring>
#include <istream>
#include <limits>
#include <ostream>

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
        for (int s = 1; s <= 2; ++s) {
            auto& dist = distance[s];
            std::fill_n(dist, extent, uint8_t(30));
            int queue[361], start = 0, end = 0;
            for (int i = 0; i < 361; ++i) {
                int p = point(i);
                if (b.color[p] == s) {
                    queue[end++] = p;
                    dist[p] = 0;
                }
            }
            while (start < end) {
                int p = queue[start++];
                if (dist[p] >= 10) continue;
                for (int d : dirs) {
                    int q = p+d;
                    if (b.color[q] == 3 || dist[q] <= dist[p]+1) continue;
                    dist[q] = dist[p]+1;
                    queue[end++] = q;
                }
            }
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

template<class B> inline float move_value(const B& b, const Surroundings& env, int p, const Shape& a) {
    int s = b.us(), own = env.distance[s][p], enemy = env.distance[3-s][p];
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
    uint16_t head[2048], pattern[extent]{}, empty[361], slot[extent];
    Position position;
    int ply, last, prev, passes, occupied;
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

struct Features {
    // The tables cover local shape, wider shape, distance and line, liberties, and recent play.
    static constexpr int wide = 65536, location = wide+131072;
    static constexpr int tactics = location+4*10*5*7*7;
    static constexpr int reply = tactics+5*5*5*4*4*3;
    static constexpr int total = reply+4*6*6*5*3;
    int key[5];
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
    }
};

struct Model {
    struct Bin { float selected = 0, prior = 0, uniform = 0; };
    std::vector<Bin> bins;
    std::vector<float> adjustment;
    std::vector<uint8_t> rollout;
    bool active() const { return !adjustment.empty(); }
    void prepare() {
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
        return 0.66f*a[f.key[0]] + 0.48f*a[f.key[1]] + 0.80f*a[f.key[2]]
             + 0.63f*a[f.key[3]] + 0.44f*a[f.key[4]];
    }
    void ablate(unsigned mask) {
        if (mask & 1) { adjustment.clear(); rollout.clear(); }
    }
    void load(std::istream& is) {
        uint32_t tag = 0;
        if (!is.read(reinterpret_cast<char*>(&tag),sizeof(tag)) || tag != 0x474f1901u)
            return;
        bins.resize(Features::total);
        if (!is.read(reinterpret_cast<char*>(bins.data()),sizeof(Bin)*bins.size())) {
            bins.clear();
            return;
        }
        prepare();
    }
    void save(std::ostream& os) const {
        if (bins.empty()) return;
        uint32_t tag = 0x474f1901u;
        os.write(reinterpret_cast<const char*>(&tag),sizeof(tag));
        os.write(reinterpret_cast<const char*>(bins.data()),sizeof(Bin)*bins.size());
    }
    void fit(const std::vector<task::Game>& games, uint64_t) {
        bins.resize(Features::total);
        task::each(games,[&](int, const Board& b, const History& h, const task::Move& m, float margin) {
            if (!m.played) return;
            Surroundings env(b);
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
                float v = move_value(b,env,p,shape);
                base[p] = std::exp(0.72f*std::min(18.0f,v));
                expected += base[p];
                obs.emplace_back(p,Features(b,env,p,shape));
            }
            if (obs.empty()) return;
            float weight = (margin*(b.us()==1?1:-1) > 0) ? 1.10f : 0.90f;
            float uniform = weight/obs.size();
            for (const auto& item : obs) {
                int p = item.first;
                float y = target[p]*(weight/mass), x = base[p]*(weight/expected);
                for (int i : item.second.key) {
                    Bin& bin = bins[i];
                    bin.selected += y;
                    bin.prior += x;
                    bin.uniform += uniform;
                }
            }
        });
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
                    float z = 0;
                    for (int d : dirs) z += b.color[p+d]==3 ? influence[p] : influence[p+d];
                    temp[p] = 0.228f*z;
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

struct Settings {
    static constexpr int simulation_scale = 552000;
    static constexpr int simulation_overhead = 120;
    static constexpr float zone_scale = 1.0f;
    static constexpr float criticality = 0.55f;
    static constexpr float ownership_prior = 0.095f;
    static constexpr float reading_scale = 1.0f;
    static constexpr float dynamic_komi = 0.65f;
    static constexpr int global_choice = 64;
    static constexpr int local_reply = 84;
    static constexpr int local_pressure = 27;
    static constexpr float exploration = 0.85f;
    static constexpr float bias = 0.12f;
    static constexpr float rave_equiv = 220.0f;
    static constexpr float policy_scale = 0.72f;
    static constexpr float learned_scale = 0.90f;
    static constexpr int expand_after = 5;
};

struct Rollout {
    const Model& model;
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
        if (model.active()) w = model.rollout[canonical.code[s-1][b.pattern[p]]];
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
    int pick(const SimBoard& b) {
        int p = urgent(b);
        if (p) return p;
        if (chance(Settings::local_reply)) {
            p = reply(b,b.last);
            if (p) return p;
        }
        int n = 361-b.occupied;
        if (!n) return 0;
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
    void add(int p, int step, int s) {
        if (p && !first[p]) first[p] = int16_t(s == 1 ? step : -step);
    }
};

struct Edge {
    int move, child = -1, count = 0;
    float prior, shape_bias, sum = 0, amaf_sum = 0, amaf_weight = 0;
    float ownership = 0, joint = 0;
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
    std::vector<Node> nodes;
    History history{};
    int root = 0, allocated_edges = 0;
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
    void expand(Node& node, const SimBoard& b, int depth) {
        Surroundings env(b);
        Zones zones(b);
        float maximum = -100.0f, norm = 0;
        auto& edges = node.children;
        edges.reserve(362-b.occupied);
        for (int i = 0; i < 361-b.occupied; ++i) {
            int p = b.empty[i];
            if (!b.permissible(p,history)) continue;
            Shape a = inspect(b,p);
            if (a.eye && !a.save) continue;
            if (a.liberties <= 1 && !a.capture && a.mass > 1) continue;
            float v = move_value(b,env,p,a) + Settings::reading_scale*tactical_value(b,history,p,a,depth) + Settings::zone_scale*zones.value(b,p,a);
            if (model.active()) v += Settings::learned_scale*model.evaluate(Features(b,env,p,a));
            if (a.liberties == 1 && !a.capture) v -= 1.2f;
            edges.emplace_back(p,v,0);
            maximum = std::max(maximum,v);
        }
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
    int select(const Node& node) {
        float parent = node.count ? node.sum/node.count : 0.5f;
        float scale = Settings::exploration*std::sqrt(float(node.count+2));
        float inv = 1.0f/(node.evaluated+20);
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
                value += Settings::criticality*std::max(0.0f,cov);
                value += Settings::ownership_prior*(own*(1-own)-0.25f)/(1+0.05f*n);
            }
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
    void simulate(const SimBoard& start) {
        SimBoard b = start;
        Trace trace;
        int path[64], picks[64], depth = 0, nd = root;
        while (b.passes < 2 && b.ply < limit && depth < 64) {
            if (nodes[nd].children.empty()) {
                if (nodes[nd].count < Settings::expand_after && nd != root) break;
                expand(nodes[nd],b,depth);
            }
            int j = select(nodes[nd]);
            int p = nodes[nd].children[j].move;
            path[depth] = nd;
            picks[depth++] = j;
            trace.add(p,depth,b.us());
            b.play(p,history);
            int child = nodes[nd].children[j].child;
            if (child < 0) {
                child = int(nodes.size());
                nodes[nd].children[j].child = child;
                nodes.emplace_back();
            }
            nd = child;
        }
        Rollout rollout{model,random,history};
        int stop = std::min(limit, start.ply + 130 + (361-start.occupied)*2);
        while (b.passes < 2 && b.ply < stop) {
            int p = rollout.pick(b);
            trace.add(p,b.ply-start.ply+1,b.us());
            b.play(p,history);
        }
        uint8_t owners[extent];
        float area = float(b.area(owners));
        float black = outcome(area);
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
                float weight = 1.0f-decay*(when-k-1);
                e.amaf_weight += weight;
                e.amaf_sum += weight*v;
            }
        }
    }
    int search(const Board& b, const History& h, int budget, task::Counts& out) {
        history = h;
        SimBoard start(b);
        if (nodes[root].children.empty()) expand(nodes[root],start,0);
        int runs = std::min({3072,std::max(0,budget),
                    Settings::simulation_scale/(Settings::simulation_overhead+361-b.occupied)});
        target = komi;
        for (int k = 0; k < runs; ++k) {
            if ((k==0 || k==32) && nodes[root].count>=24) {
                float average = nodes[root].area_sum/nodes[root].count;
                target = komi+Settings::dynamic_komi*std::clamp(average-komi,-80.0f,80.0f);
            }
            simulate(start);
        }
        const auto& edges = nodes[root].children;
        int best = -1, total = 0;
        for (int j = 0; j < int(edges.size()); ++j) {
            const Edge& e = edges[j];
            if (!b.legal(e.move,h)) continue;
            if (e.count) { out[e.move] = e.count; total += e.count; }
            if (best < 0 || e.prior > edges[best].prior) best = j;
        }
        if (best >= 0 && !total) out[edges[best].move] = 1;
        if (best < 0) out[0] = 1;
        return runs;
    }
};
}
