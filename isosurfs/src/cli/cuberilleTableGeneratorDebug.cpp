//------------------------------------------------------------------------
//  Copyright (C) Gabriel Taubin
//  Time-stamp: <2026-06-28 17:07:27 taubin>
//------------------------------------------------------------------------
//
// cuberilleTableGenerator.cpp
//
// Copyright (c) 2026 Gabriel Taubin
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//     * Redistributions of source code must retain the above copyright
//       notice, this list of conditions and the following disclaimer.
//     * Redistributions in binary form must reproduce the above copyright
//       notice, this list of conditions and the following disclaimer in the
//       documentation and/or other materials provided with the distribution.
//     * Neither the name of the Brown University nor the
//       names of its contributors may be used to endorse or promote products
//       derived from this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
// ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL GABRIEL TAUBIN BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
// LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include <string>
#include <iostream>
#include <iomanip>
#include "util/Partition.hpp"

using namespace std;

bool   debug = false;

void usage() {
  cerr << "USAGE: ctg [options]" << endl;
  cerr << "   -h|--help" << endl;
  cerr << "   -d|--debug" << endl;
  cerr << endl;
  exit(0);
}

void error(const char *msg) {
  cerr << "ERROR: cuberilleTableGenerator1 | " << ((msg)?msg:"") << endl;
  exit(0);
}


//    vertices      //    edges                 //    faces
//      6-----7     //        [6]---11---[7]    //        1
//     /|    /|     //        /|         /|     //        | 3
//    4-----5 |     //       6 2        7 3     //        |/
//    | 2---|-3     //      /  |       /  |     //    4---+---5
//    |/    |/      //    [4]---10---[5]  |     //       /|
//    0-----1       //     |   |      |   |     //      2 |
//                  //     |  [2]--9--|--[3]    //        0
//     i            //     0  /       1  /      //
//     | j          //     | 4        | 5       //
//     |/           //     |/         |/        //
//     +---k        //    [0]---8----[1]        //

const int edgeTable[12][2] = {
  /* _edgeTable[ 0] = */ {0,4}, // +4 | [i,i+1],j      ,k
  /* _edgeTable[ 1] = */ {1,5}, // +4 | [i,i+1],j      ,k+1
  /* _edgeTable[ 2] = */ {2,6}, // +4 | [i,i+1],j+1    ,k
  /* _edgeTable[ 3] = */ {3,7}, // +4 | [i,i+1],j+1    ,k+1
  /* _edgeTable[ 4] = */ {0,2}, // +2 | i      ,[j,j+1],k
  /* _edgeTable[ 5] = */ {1,3}, // +2 | i      ,[j,j+1],k+1
  /* _edgeTable[ 6] = */ {4,6}, // +2 | i+1    ,[j,j+1],k
  /* _edgeTable[ 7] = */ {5,7}, // +2 | i+1    ,[j,j+1],k+1
  /* _edgeTable[ 8] = */ {0,1}, // +1 | i      ,j      ,[k,k+1]
  /* _edgeTable[ 9] = */ {2,3}, // +1 | i      ,j+1    ,[k,k+1]
  /* _edgeTable[10] = */ {4,5}, // +1 | i+1    ,j      ,[k,k+1]
  /* _edgeTable[11] = */ {6,7}  // +1 | i+1    ,j+1    ,[k,k+1]
};

//////////////////////////////////////////////////////////////////////
int main(int argc, char **argv) {

  // process command line arguments ////////////////////////////////////
  for(int i=1;i<argc;i++) {
    if(string(argv[i])=="-h" || string(argv[i])=="-help") {
      usage();
    } else if(string(argv[i])=="-d" || string(argv[i])=="-debug") {
      debug = !debug;
    } else if(string(argv[i])[0]=='-') {
      error("unknown option");
    }
  }

  // output goes to stdout
  if(debug) {
    cerr << "cuberilleTableGenerator {" << endl;
  }

  // start /////////////////////////////////////////////////////////////
  bool success = false;

  // data structure to hold the cuberille manifold connectivity table
  char table[256][8];

  int code,corner,i,j,k,corners;

  // initialize table to -1's
  for(code=0;code<256;code++) {
    for(corner=0;corner<8;corner++) {
      table[code][corner] = -1;
    }
  }

  // generate table
  if(debug) {
    cerr << "  generating table {" << endl;
  }

  bool sgn[8];
  Partition p(8);
  
  for(code=0;code<256;code++) {
    
    if(debug) {
      cerr << "    code = " << code << endl;
      cerr << "    sgn = ";
    }

    for(i=0;i<8;i++) {
      sgn[i] = (code>>i)&0x1;
      if(debug) {
        cerr << sgn[i];
      }
    }

    if(debug) {
      cerr << endl;
    }

    p.reset(8);
    for(k=0;k<12;k++) {
      i = edgeTable[k][0];
      j = edgeTable[k][1];
      if(sgn[i]==1 && sgn[j]==1) // ignore sgn[i]==0 && sgn[j]==0
        p.join(i,j);
    }
    
    for(corners=i=0;i<8;i++) {
      if(p.getSize(i)>0 && sgn[i]) { 
        table[code][i] = corners++;
      }
    }
    for(j=0;j<8;j++) {
      if(p.getSize(j)==0 && sgn[i]) { 
        i = p.find(j);
        table[code][j] = table[code][i];
      }
    }

    if(debug) {
      cerr << "    corners = " << corners << endl;

      cerr << "    table["<<code<<"] = { ";
      for(corner=0;corner<8;corner++) {
        cerr << setw(2) << (int)(table[code][corner]) << " ";
      }
      cerr << "}" << endl;
    }

    
    if(debug) {
      cerr << endl;
    }
  }

  // end generate table
  if(debug) {
    cerr << "  }" << endl << endl;
  }

  // write cuberille table as a hpp file ///////////////////////////////
  if(debug) {
    cerr << "  writing cuberile table as C++ header file {" << endl;
  }

  cout << "#ifndef CUBERILLE_TABLE_HPP" << endl;
  cout << "#define CUBERILLE_TABLE_HPP" << endl;
  cout << endl;
  cout << "namespace cuberille {" << endl;
  cout << endl;
  cout << "  const char table[256][8] = {" << endl;
  for(code=0;code<256;code++) {
    cout << "    {";
    for(corner=0;corner<7;corner++) {
      cout << setw(2) << (int)(table[code][corner]) << ",";
    }
    cout << setw(2) << (int)(table[code][7]) << "}";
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

  if(debug) {
    cerr << endl << "  }" << endl;
  }
  
  // end ///////////////////////////////////////////////////////////////

  if(debug) {
    cerr << "}" << endl;
    fflush(stderr);
  }

  return 0;
}
