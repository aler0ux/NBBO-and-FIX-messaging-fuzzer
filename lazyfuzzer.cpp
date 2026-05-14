#include "LazyFuzzer.hpp"
#include <cstdlib> 
#include <iostream>

LazyFuzzyStream::LazyFuzzyStream(size_t cap, size_t total) 
    : capacity_(cap), 
      total_messages_(total) {
    //TODO: BUFFER INITIALISATION
    }
void LazyFuzzyStream::mutate_nbbo(NBBO& msg) noexcept {
    //TODO:CREATE METHOD
}

void LazyFuzzyStream::mutate_fix(FIXMessage& fix) noexcept {
    //TODO:CREATE METHOD
}