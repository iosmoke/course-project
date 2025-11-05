#include "vector_impl.h"
#include <cassert>
#include <iostream>
#include <string>


int main() {
    Vector<int> v1;
    assert(v1.empty());
    assert(v1.size() == 0);
    assert(v1.capacity() == 0);

    Vector<int> v2(3);
    assert(v2.size() == 3);

    Vector<int> v3(3, 7);
    for (size_t i = 0; i < v3.size(); ++i) {
        assert(v3[i] == 7);
    }

    Vector<int> v4(v3);
    assert(v4.size() == v3.size());
    for (size_t i = 0; i < v4.size(); ++i) {
        assert(v4[i] == 7);
    }

    Vector<int> v5(std::move(v4));
    assert(v5.size() == 3);
    assert(v4.size() == 0);

    Vector<int> a(2, 5);
    Vector<int> b;
    b = a;
    assert(b.size() == 2 && b[0] == 5);

    Vector<int> c;
    c = std::move(a);
    assert(c.size() == 2);
    assert(a.size() == 0);

    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    assert(v.size() == 3);
    assert(v[2] == 30);

    v.pop_back();
    assert(v.size() == 2);
    assert(v.back() == 20);

    struct Obj {
        int x;
        std::string s;
        Obj() : x(0), s() {
        }
        Obj(int a, std::string b) : x(a), s(std::move(b)) {
        }
    };
    Vector<Obj> vo;
    vo.emplace_back(1, "str");
    assert(vo.size() == 1);
    assert(vo[0].x == 1 && vo[0].s == "str");

    Vector<int> vv(2, 9);
    assert(vv.at(1) == 9);
    bool caught = false;
    try {
        vv.at(5);
    } catch (...) {
        caught = true;
    }
    assert(caught);

    vv[0] = 11;
    assert(vv.front() == 11);
    vv.back() = 22;
    assert(vv.back() == 22);
    assert(vv.data()[1] == 22);

    Vector<int> vr;
    vr.reserve(10);
    assert(vr.capacity() >= 10);

    vr.push_back(1);
    vr.push_back(2);
    vr.resize(5);
    assert(vr.size() == 5);
    assert(vr[0] == 1 && vr[1] == 2);
    vr.shrink_to_fit();
    assert(vr.capacity() >= vr.size());

    Vector<int> s1(2, 8);
    Vector<int> s2(3, 4);
    s1.swap(s2);
    assert(s1.size() == 3 && s1[0] == 4);
    assert(s2.size() == 2 && s2[0] == 8);
    s1.clear();
    assert(s1.empty());

    Vector<int> itv;
    for (int i = 0; i < 5; ++i) {
        itv.push_back(i);
    }
    int sum = 0;
    for (auto it = itv.begin(); it != itv.end(); ++it) {
        sum += *it;
    }
    assert(sum == 10);

    auto it1 = itv.begin();
    auto it2 = itv.end();
    assert((it2 - it1) == 5);
    assert(*(it1 + 3) == 3);

    Vector<int> rbv;
    rbv.push_back(10);
    rbv.push_back(20);
    rbv.push_back(30);
    sum = 0;
    for (auto el : rbv) {
        sum += el;
    }
    assert(sum == 60);
    
    std::cout << "OK";
}
