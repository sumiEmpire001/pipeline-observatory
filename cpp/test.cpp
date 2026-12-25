#include "observatory.hpp"
#include <cassert>
#include <limits>
#include <stdexcept>
int main(){
 using namespace observatory;
 Report r=analyze({{"CI","success",120},{"CI","failure",60},{"Deploy","cancelled",30},{"Lint","skipped",10}});
 assert(r.total==4&&r.successes==1&&r.failures==1&&r.cancelled==1&&r.skipped==1);
 assert(success_rate(r)==0.25&&mean_duration(r)==55.0);
 assert(r.workflows.at("CI").runs==2&&r.workflows.at("CI").failures==1);
 assert(!has_success_rate(analyze({})));
 bool bad=false; try{analyze({{"CI","success",-1}});}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{analyze({{"CI","success",std::numeric_limits<double>::infinity()}});}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{analyze({{"CI","unknown",1}});}catch(const std::invalid_argument&){bad=true;} assert(bad);
}
