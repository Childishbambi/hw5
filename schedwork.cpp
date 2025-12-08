#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool fillOut(
  const AvailabilityMatrix& avail,
  const size_t dailyNeed,
  const size_t maxShifts,
  DailySchedule& sched,
  std::vector<size_t>& shifts,
  size_t n,
  size_t d
);


// Add your implementation of schedule() and other helper functions here
bool fillOut(
  const AvailabilityMatrix& avail,
  const size_t dailyNeed,
  const size_t maxShifts,
  DailySchedule& sched,
  std::vector<size_t>& shifts,
  size_t n,
  size_t d
){
  if(n == sched.size()){
    return true;
  }
  if(d == dailyNeed){
    return fillOut(avail, dailyNeed, maxShifts, sched, shifts, n + 1, 0);
  }

  for(size_t i = 0; i < avail[0].size(); i++){
    if(avail[n][i] && shifts[i] < maxShifts){

      bool worked = true;
      if(worked){
        for(size_t j = 0; j < d; j++){
          if(sched[n][j] == i){
            worked = false;
            
          }
        }
      }

      if(worked){
        sched[n][d] = i;
        shifts[i] += 1;
        if(fillOut(avail, dailyNeed, maxShifts, sched, shifts, n, d + 1)){
          return true;
        }
        shifts[i] -= 1;
        sched[n][d] = INVALID_ID;
      }
    }
  }

  return false;
}

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();

    // Add your code below
    sched = DailySchedule(avail.size(), vector<Worker_T>(dailyNeed, 0));
    std::vector<size_t> shifts(avail[0].size(), 0);
    return(fillOut(avail, dailyNeed, maxShifts, sched, shifts, 0, 0));
}
