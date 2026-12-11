// https://github.com/tatsumr/kyopro/blob/main/other/rng.cpp
struct RandomNumberGenerator {
    random_device seed_gen;
    mt19937_64 engine;
    
    RandomNumberGenerator() : engine(seed_gen()) {}

    // [a, b)
    template <class T>
    T operator()(T a, T b) {
        uniform_int_distribution<T> dist(a, b - 1);
        return dist(engine);
    }

    // [0.0, 1,0)
    long double operator()() {
        uniform_real_distribution<long double> dist;
        return dist(engine);
    }
} rng;
