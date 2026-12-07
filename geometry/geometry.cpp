// https://github.com/tatsumr/kyopro/blob/main/geometry/geometry.cpp
template <class T>
struct Point {
    T x, y;
    
    Point() : x(0), y(0) {}
    Point(T _x, T _y) : x(_x), y(_y) {}

    Point& operator+=(const Point& rhs) { x += rhs.x, y += rhs.y; return *this; }
    Point& operator-=(const Point& rhs) { x -= rhs.x, y -= rhs.y; return *this; }

    Point operator-() const { return Point(-x, -y); }

    friend Point operator+(const Point& lhs, const Point& rhs) { return Point(lhs) += rhs; }
    friend Point operator-(const Point& lhs, const Point& rhs) { return Point(lhs) -= rhs; }
    friend bool operator==(const Point& lhs, const Point& rhs) { return lhs.x == rhs.x && lhs.y == rhs.y; }
    friend bool operator!=(const Point& lhs, const Point& rhs) { return lhs.x != rhs.x || lhs.y != rhs.y; }
    friend bool operator<(const Point& lhs, const Point& rhs) { return (lhs.x != rhs.x ? lhs.x < rhs.x : lhs.y < rhs.y); }
    friend ostream& operator<<(ostream& os, const Point& p) { return os << p.x << " " << p.y; }
};

template <class T>
T cross(const Point<T> &a, const Point<T> &b) {
    return a.x * b.y - a.y * b.x;
}

template <class T>
void argument_sort(vector<Point<T>> &ps) {
    auto cmp = [&](const Point<T> &a, const Point<T> &b) -> bool {
        int ah = (a.y < 0 || (a.y == 0 && a.x < 0));
        int bh = (b.y < 0 || (b.y == 0 && b.x < 0));
        if (ah != bh) return ah < bh;
        return cross(a, b) > 0;
    };
    sort(ps.begin(), ps.end(), cmp);
}
