# CS3339-Cache-Sim
Josh Boubel
This program takes cache parameters and memory addresses and simulates cache behavior
reporting hits or misses for each cache

## features
configurable cache size and associativity
single word blocks
LRU replacement policy
empty cache initialization

## Requirements 
C++ compiler (g++)

## building
compile with:
g++ -o cache_sim cache_sim.cpp -lm

## running
run with:
./cache_sim <num_entries> <associativity> <input_file>
  Parameters
  num_entries: Total number of cache entries (must be power of two)
  associativity: Cache associativity (must evenly divide num_entries)
  input_file: Path to file containing memory addresses
    The input file should contain space-separated memory addresses on a single line:
    ex: 1 2 3 4 5...
  

