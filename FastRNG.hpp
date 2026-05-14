#pragma once
#include <cstdint>

//implement xoroshiro128+ with SplitMix64
class FastRNG {
private:
    uint64_t s[2]; //try to keep state in registers
    //bitwise rotation
    static uint64_t splitmix64(uint64_t& state) noexcept 
    {
        //use stafford mix13 numbers for uniform distribution and full period 
        uint64_t z = (state += 0x9e3779b97f4a7c15ULL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }
public:
    //default contructor with some seed
    FastRNG(uint64_t seed = 0x8817264546332525ULL)
    {
        set_seed(seed);
    }
    //set to deterministic starting point to allow replay
    void set_seed(uint64_t seed) noexcept
    {
        uint64_t sm_state = seed;
        s[0] = splitmix64(sm_state);
        s[1] = splitmix64(sm_state);
    }
    static inline uint64_t rotl(const uint64_t x, int k) noexcept
    {
        return (x << k) | (x >> (64 - k));
    }
    //generator
    inline uint64_t next() noexcept
    {
        const uint64_t s0 = s[0];
        uint64_t s1 = s[1];
        const uint64_t result = s0 + s1;
        s1 ^= s0;
        //rotate left
        s[0] = ((s0 << 24) | (s0 >> 40)) ^ s1 ^ (s1 << 16); 
        s[1] = (s1 << 37) | (s1 >> 27);                     

        return result;
    }
};