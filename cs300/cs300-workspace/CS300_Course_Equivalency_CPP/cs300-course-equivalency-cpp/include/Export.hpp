#pragma once
#include "SearchService.hpp"
#include "TransferPlan.hpp"
#include <ostream>

void exportPlanCsv(std::ostream& output, const SearchService& service, const ITransferPlan& plan);
