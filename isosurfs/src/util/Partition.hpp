//------------------------------------------------------------------------
//  Copyright (C) Gabriel Taubin
//  Time-stamp: <2026-06-28 15:39:57 taubin>
//------------------------------------------------------------------------
//
// Partition.hpp
//
// Copyright (c) 2026 Gabriel Taubin
// All rights reserved.

#ifndef _PARTITION_HPP_
#define _PARTITION_HPP_

#include <vector>

using namespace std;

class Partition {

  // this class implements the Fast Union-Find data structure
  //
  // Reference
  // https://en.wikipedia.org/wiki/Disjoint-set_data_structure
  
public:

  // create a partition of the N elements {0,1,2,...,N-1} where
  // every element is a singleton {0},{1},{2},...,{N-1}
          Partition(const int nElements);

  // delete the current partition and create a new partition of the N
  // elements {0,1,2,...,N-1} where every element is a singleton
  // {0},{1},{2},...,{N-1}; the number of elements N can be different
  // from the one previously set by the constructor or by a previous
  // call to this method
  virtual void reset(const int nElements);

  // returns the current number of elements; i.e. the value of the
  // parameter N passed to the constructore or to the reset(N) method 
  int     getNumberOfElements()          const;

  // returns the current number of parts; immediately after
  // constructed or reset, the the number of parts should be equal to
  // the number of elements because each element becomes a singleton
  int     getNumberOfParts()             const;

  // the class assigns each part a unique non-negative ID number; this
  // method return the part ID number of the part containing element i;
  // if the element index is out of range this method returns -1
  int     find(const int i);

  // if elements i and j belong to the same part, this method returns
  // the ID of the part containing the two elements; otherwise, the
  // two parts are joined into a single part, and the ID of the new
  // part is returned; the ID of the new part resulting from joining
  // the previous two is not guaranteed to have any relation with the
  // IDs of the original two parts; the old IDs are not longer valid;
  // if either one of the two element indices is out of range this
  // method returns -1
  virtual int join(const int i, const int j);

  // returns the number of elements in the part containing the element
  // i; if the element index is out of range this method returns 0
  int     getSize(const int i)           const;
  
protected: // so that they are accesible to SplittablePartition methods

  int         _nParts;
  vector<int> _parent;
  vector<int> _size;

};

#endif /* _PARTITION_HPP_ */
