//------------------------------------------------------------------------
//  Copyright (C) Gabriel Taubin
//  Time-stamp: <2026-06-28 17:30:21 taubin>
//------------------------------------------------------------------------
//
// cuberilleTableGenerator.cpp
//
// Copyright (c) 2026 Gabriel Taubin
// All rights reserved.

#include <string>
#include <iostream>
#include <iomanip>
#include "util/Partition.hpp"

using namespace std;

void usage() {
  cerr << "USAGE: ctg [options]" << endl;
  cerr << "   -h|--help" << endl;
  cerr << endl;
  exit(0);
}

void error(const char *msg) {
  cerr << "ERROR: cuberilleTableGenerator1 | " << ((msg)?msg:"") << endl;
  exit(0);
}


//      corners     //             edges        //
//      6-----7     //        [6]---11---[7]    //
//     /|    /|     //        /|         /|     //
//    4-----5 |     //       6 2        7 3     //
//    | 2---|-3     //      /  |       /  |     //
//    |/    |/      //    [4]---10---[5]  |     //
//    0-----1       //     |   |      |   |     //
//                  //     |  [2]--9--|--[3]    //
//                  //     0  /       1  /      //
//                  //     | 4        | 5       //
//                  //     |/         |/        //
//                  //    [0]---8----[1]        //

const int cubeEdge[12][2] = {
 {0,4} /*  0 */, {1,5} /*  1 */, {2,6} /*  2 */, {3,7} /*  3 */,
 {0,2} /*  4 */, {1,3} /*  5 */, {4,6} /*  6 */, {5,7} /*  7 */,
 {0,1} /*  8 */, {2,3} /*  9 */, {4,5} /* 10 */, {6,7} /* 11 */
};

//////////////////////////////////////////////////////////////////////
int main(int argc, char **argv) {

  // process command line arguments ////////////////////////////////////
  for(int i=1;i<argc;i++) {
    if(string(argv[i])=="-h" || string(argv[i])=="-help") {
      usage();
    } else if(string(argv[i])[0]=='-') {
      error("unknown option");
    }
  }

  // output goes to stdout

  // data structure to hold the cuberille manifold connectivity table
  char cuberilleTable[256][8];
  unsigned char cuberilleCorners[256];

  int code,corner,i,j,k,corners;

  // initialize table to -1's
  for(code=0;code<256;code++) {
    cuberilleCorners[code] = 0;
    for(corner=0;corner<8;corner++)
      cuberilleTable[code][corner] = -1;
  }

  // generate table ////////////////////////////////////////////////////
  
  bool sgn[8];
  Partition p(8);
  
  for(code=0;code<256;code++) {

    for(i=0;i<8;i++)
      sgn[i] = (code>>i)&0x1;

    p.reset(8);

    for(k=0;k<12;k++) {
      i = cubeEdge[k][0];
      j = cubeEdge[k][1];
      if(sgn[i]==1 && sgn[j]==1) // ignore sgn[i]==0 && sgn[j]==0
        p.join(i,j);
    }
    
    for(corners=i=0;i<8;i++) {
      if(p.getSize(i)>0 && sgn[i])
        cuberilleTable[code][i] = corners++;
    }
    cuberilleCorners[code] = corners;
    
    for(j=0;j<8;j++) {
      if(p.getSize(j)==0 && sgn[i]) { 
        i = p.find(j);
        cuberilleTable[code][j] = cuberilleTable[code][i];
      }
    }
  }

  // write cuberille table as a hpp file ///////////////////////////////

  cout << "#ifndef CUBERILLE_TABLE_HPP" << endl;
  cout << "#define CUBERILLE_TABLE_HPP" << endl;
  cout << endl;
  cout << "namespace cuberille {" << endl;
  cout << endl;
  cout << "  const unsigned char corners[256] = {" << endl;
  for(code=0;code<256;code++) {
    cout << setw(6) << (int)(cuberilleCorners[code]);
    if(code<255)
      cout << ",";
    else
      cout << " ";
    cout << " // " << setw(3) << code << endl;
  }
  cout << "  };" << endl;
  cout << endl;
  cout << "  const char table[256][8] = {" << endl;
  for(code=0;code<256;code++) {
    cout << "    {";
    for(corner=0;corner<7;corner++) {
      cout << setw(2) << (int)(cuberilleTable[code][corner]) << ",";
    }
    cout << setw(2) << (int)(cuberilleTable[code][7]) << "}";
    if(code<255)
      cout << ",";
    else
      cout << " ";
    cout << " // " << setw(3) << code << endl;
  }
  cout << "  };" << endl;


  cout << endl;
  cout << "};" << endl;
  cout << endl;
  cout << "#endif // CUBERILLE_TABLE_HPP" << endl;
  
  // end ///////////////////////////////////////////////////////////////

  return 0;
}
