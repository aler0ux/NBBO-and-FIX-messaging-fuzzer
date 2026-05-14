#pragma once
#include "FastRNG.hpp"

//Force exact struct size
#pragma pack(push, 1)


struct NBBO {
    double bid_price;
    double ask_price;
    int32_t bid_size; //signed
    int32_t ask_size; //signed
};
struct FIXMessage {
    uint64_t cl_ord_id; //Tag 11
    double last_px; //Tag 31
    int32_t last_qty; //Tag 32
    int32_t leaves_qty; //Tag 151
    uint8_t ord_status; //Tag 39
    uint8_t exec_type; //Tag 150
};

enum class MsgType : uint8_t {
    UNKNOWN = 0,
    NBBO_UPDATE = 1,
    FIX_MSG = 2
};


//Let message take exactly 1 cache line
struct alignas(64) StreamMessage {
    MsgType type;
    uint16_t length;
    union {
        NBBO nbbo;
        FIXMessage fix;
    };
};
#pragma pack(pop, 1)

class LazyFuzzyStream {
private:
    StreamMessage* buffer_;
    size_t head_ = 0;
    size_t capacity_;
    size_t total_messages_;
    FastRNG rng_;

    //Mutator methods
    void mutate_nbbo(NBBO& msg) noexcept;
    void mutate_fix(FIXMessage& fix) noexcept;

public:
    LazyFuzzyStream(size_t cap, size_t total);
    //Make non copyable
    LazyFuzzyStream(const LazyFuzzyStream&) = delete;
    LazyFuzzyStream& operator=(const LazyFuzzyStream&) = delete;

    //Boolean method to check is stream is empty
    [[nodiscard]] inline bool is_done() const noexcept {
        return head_ >= total_messages_;
    }

    //non deterministic boolean fuzzing flag
    [[nodiscard]] inline bool should_fuzz() noexcept {
        return (rng_.next() % 100) == 0; 
    }

    //Get first element
    [[nodiscard]] const StreamMessage& peek() const noexcept {
        return buffer_[head_ % capacity_];
    }
    //Pull the message from the stream and move to next
    const StreamMessage& get_next() 
    {
        StreamMessage& ref = buffer_[head_++ % capacity_];
        if (should_fuzz())
        {
            //Pattern match on message type
            switch (ref.type) 
            {
                case MsgType::NBBO_UPDATE: [[likely]] //declare as default branch for cold startup
                    mutate_nbbo(ref.nbbo);
                    break;
                case MsgType::FIX_MSG: [[unlikely]]
                    mutate_fix(ref.fix);
                    break;
                default:
                    break;
            }
        }
        return ref;
    }   
};
