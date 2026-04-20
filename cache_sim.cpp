#include<iostream>
#include<fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

class Entry {
public:
  Entry(){
    valid = false;
    tag = 0;
    ref = 0;
  }
  ~Entry();
  void display(ofstream& outfile){
    outfile << "Tag: " << tag << " valid: " << valid << " ref: " << ref << endl;
  }

  void set_tag(int _tag) { tag = _tag; }
  int get_tag() { return tag; }

  void set_valid(bool _valid) { valid = _valid; }
  bool get_valid() { return valid; }

  void set_ref(int _ref) { ref = _ref; }
  int get_ref() { return ref; }

private:  
  bool valid;
  unsigned tag;
  int ref;
};

class Cache {
public:
  Cache(int n_entries, int associativity){
    assoc = associativity;
    num_entries = n_entries;
    num_sets = entries / associativity;

    index_bits = 0;
    int t = num_sets;
    while (t > 1){
      t >>= 1;
      index_bits++;
    }

    entries = new Entry*[num_sets];
    for (int x = 0; x < num_sets; x++) {
      entries[x] = new Entry[assoc];
    }
  }
  ~Cache(){
    for (int x = 0; x < num_sets; x++) {
    delete[] entries[x];
    }
    delete[] entries;
  }

  void display(ofstream& outfile) {
    outfile << "cache configuration: "<< endl;
    outfile << "total entries: " << num entries << endl;
    outfile << "associativity: " << assoc << endl;
    outfile << "number of sets: " << num_sets << endl;

    for (int x = 0; x < num_sets; x++){
      outfile << "set " << i << ": ";
      for (int y = 0; y < assoc; y++){
        if (entries[x][y].getvalid()){
          outfile << "[tag:" << entries[x][y].get_tag() << "] ";
        }
        else{
          outfile << "[empty] "
        }
        }
        outfile << endl;
      }
    }
  }


  int get_index(unsigned long addr){
    return addr & ((1 << index_bits)-1);
  }
  int get_tag(unsigned long addr){
    return addr >> index_bits;
  }

  unsigned long retrieve_addr(int way, int index){
    if(way >= 0 && way < assoc && index >= 0 && index < num_sets) {
      if (entries[index][way].get_valid()){
        return (entries[index][way].get_tag() << index_bits) | index;
      }
    }
    return 0;
  }
  
  bool hit(ofstream& outfile, unsigned long addr){
    int index = get_index(addr);
    unsigned long tag = get_tag(addr);
    for (int x = 0; x < assoc; x++){
      if(entries[index][x].get_valid() && entries[index][x].get_tag() == tag){
        entries[index][x].set_ref(0);
        for (int y = 0; y < assoc; y++){
          if (y != x && entries[index][y].get_valid()){
            entries[index][y].set_ref(entries[index][y].get_ref() + 1);

          }
        }
        return true;

      }
    }
    return false;
  }

  void update(ofstream& outfile, unsigned long addt){
    int index = get_index(addr);
    unsigned long tag = get_tag(addr);
    
    int replace_way = 0;
    int max_ref = -1;
    
    for (int i = 0; i < assoc; i++) {
      if (!entries[index][i].get_valid()) {
        replace_way = i;
        break;
      }
      if (entries[index][i].get_ref() > max_ref) {
        max_ref = entries[index][i].get_ref();
        replace_way = i;
      }
    }
    entries[index][replace_way].set_valid(true);
    entries[index][replace_way].set_tag(tag);
    entries[index][replace_way].set_ref(0);
    
    for (int i = 0; i < assoc; i++) {
      if (i != replace_way && entries[index][i].get_valid()) {
        entries[index][i].set_ref(entries[index][i].get_ref() + 1);
      }
    }
  }

  
private:
  int assoc;
  unsigned num_entries;
  int num_sets;
  Entry **entries;
  int index_bits;
};

int main(int argc, char* argv[]) {
  // check command line arguments
  if (argc != 4) {
    cerr << "Usage: " << argv[0] << " num_entries associativity input_file" << endl;
    return 1;
  }
  
  int num_entries = atoi(argv[1]);
  int associativity = atoi(argv[2]);
  string input_filename = argv[3];
  
  // validate inputs
  if (num_entries <= 0 || associativity <= 0 || num_entries % associativity != 0) {
    cerr << "Error: Invalid cache configuration" << endl;
    return 1;
  }
  
  // create cache
  Cache cache(num_entries, associativity);
  
  // open input file
  ifstream infile(input_filename);
  if (!infile.is_open()) {
    cerr << "Error: Cannot open input file " << input_filename << endl;
    return 1;
  }
  
  // open output file
  ofstream outfile("cache_sim_output.txt");
  if (!outfile.is_open()) {
    cerr << "Error: Cannot create output file" << endl;
    return 1;
  }
  
  // read memory addresses and simulate
  string line;
  getline(infile, line);
  istringstream iss(line);
  unsigned long addr;
  
  while (iss >> addr) {
    if (cache.hit(addr)) {
      outfile << addr << " : HIT" << endl;
    } else {
      outfile << addr << " : MISS" << endl;
      cache.update(addr);
    }
  }
  
  infile.close();
  outfile.close();
  
  cout << "Simulation complete. Results written to cache_sim_output.txt" << endl;
  
  return 0;
}
