#include "Export.hpp"
#include "Csv.hpp"

void exportPlanCsv(std::ostream& out, const SearchService& service, const ITransferPlan& plan) {
    writeCsvRow(out, {"transferInstitution", "transferCourse", "receiveInstitution",
                      "equivalentCourse", "comments", "beginDate", "endDate"});
    for (const auto id : plan.items()) {
        const auto& r = service.at(id);
        writeCsvRow(out, {r.transferInstitution, r.transferCourse, r.receiveInstitution,
                          r.equivalentCourse, r.comments, r.beginDate, r.endDate});
    }
}
