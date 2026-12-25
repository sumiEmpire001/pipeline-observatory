#pragma once
#include <cmath>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
namespace observatory {
struct Run { std::string workflow, conclusion; double duration_seconds; };
struct Workflow { std::size_t runs=0, failures=0; double total_seconds=0; };
struct Report { std::size_t total=0, successes=0, failures=0, cancelled=0, skipped=0; double total_seconds=0; std::unordered_map<std::string,Workflow> workflows; };
inline Report analyze(const std::vector<Run>& runs) {
 Report r;
 for(const auto& run:runs) {
  if(run.workflow.empty()||!std::isfinite(run.duration_seconds)||run.duration_seconds<0) throw std::invalid_argument("invalid workflow or duration");
  if(run.conclusion!="success"&&run.conclusion!="failure"&&run.conclusion!="cancelled"&&run.conclusion!="skipped") throw std::invalid_argument("unknown conclusion");
  ++r.total; if(run.conclusion=="success")++r.successes; else if(run.conclusion=="failure")++r.failures; else if(run.conclusion=="cancelled")++r.cancelled; else ++r.skipped;
  r.total_seconds+=run.duration_seconds; if(!std::isfinite(r.total_seconds)) throw std::overflow_error("duration total overflow");
  Workflow& w=r.workflows[run.workflow]; ++w.runs; if(run.conclusion=="failure")++w.failures; w.total_seconds+=run.duration_seconds;
  if(!std::isfinite(w.total_seconds)) throw std::overflow_error("workflow duration overflow");
 }
 return r;
}
inline bool has_success_rate(const Report& r){return r.total!=0;}
inline double success_rate(const Report& r){if(!has_success_rate(r)) throw std::logic_error("empty report has no success rate"); return static_cast<double>(r.successes)/r.total;}
inline double mean_duration(const Report& r){if(!r.total) throw std::logic_error("empty report has no mean duration"); return r.total_seconds/r.total;}
}
