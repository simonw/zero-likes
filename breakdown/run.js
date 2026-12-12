const fs=require('fs')
let data=fs.readFileSync('film.cpp','utf8')
data=data.slice(0,data.indexOf(' int start=argc>'))
data=data.replace('int main(int argc,char**argv){','#include "breakdown/panels.cpp"\nint main(int argc,char**argv){')
data+=`
 for(int idx=0;idx<6;idx++){
    auto& bg=backgrounds[idx];bg.resize(NPX);
    FILE*fp=fopen(("breakdown/h"+to_string(idx)+".rgb").c_str(),"rb");
    assert(fread(bg.data(),1,NPX,fp)==NPX); fclose(fp);
 }
 vector<pair<int,int>> jobs;
 for(int idx=0;idx<6;idx++){
  int ix=0;while(edits[ix].id!=choice[idx])ix++;
  int l=edits[ix].start,r=edits[ix+1].start;
  if(argc>1)jobs.push_back({idx,(l+r)/2});
  else for(int j=l;j<r;j++)jobs.push_back({idx,j});
 }
 const int K=14;
 vector<vector<B>> results(K,vector<B>(NPX));
 for(int k=0;k<jobs.size();k+=K){
  int m=min(K,int(jobs.size())-k);
  #pragma omp parallel for schedule(dynamic,1)
  for(int n=0;n<m;n++)compose(jobs[k+n].first,jobs[k+n].second,results[n].data());
  for(int n=0;n<m;n++)fwrite(results[n].data(),1,NPX,stdout);
 }
}
`
fs.writeFileSync("breakdown/show.cpp",data)
