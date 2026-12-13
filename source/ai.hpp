#pragma once
#include "cache.hpp"
struct AIEntry {Handle h{};FlashClock clock{};GeometryMemo geometry{};};
struct AITracker {
 static constexpr unsigned capacity=4;
 AIEntry cars[capacity]{};unsigned count=0;
 static bool eligible(Handle h,Handle current,Handle parked){return h.valid()&&!(h==current)&&!(h==parked);}
 void replace(const Handle* selected,unsigned n){
  AIEntry next[capacity]{};unsigned used=0;
  for(unsigned i=0;i<n&&used<capacity;++i){Handle h=selected[i];if(!h.valid())continue;bool duplicate=false;for(unsigned j=0;j<used;++j)if(next[j].h==h)duplicate=true;if(duplicate)continue;
   next[used].h=h;for(unsigned j=0;j<count;++j)if(cars[j].h==h){next[used]=cars[j];break;}++used;
  }for(unsigned i=0;i<capacity;++i)cars[i]=next[i];count=used;
 }
};

// Sorted bounded selection; a duplicate handle never consumes another slot.
struct AISelection {
 Handle handles[AITracker::capacity]{};float distances[AITracker::capacity]{};unsigned count=0;
 bool add(Handle h,float d,unsigned limit){
  if(!h.valid()||!(d>=0)||!limit)return false; if(limit>AITracker::capacity)limit=AITracker::capacity;
  for(unsigned i=0;i<count;++i)if(handles[i]==h)return false;
  unsigned at=0;while(at<count&&distances[at]<=d)++at;if(at>=limit)return false;
  if(count<limit)++count;for(unsigned i=count-1;i>at;--i){handles[i]=handles[i-1];distances[i]=distances[i-1];}
  handles[at]=h;distances[at]=d;return true;
 }
};
