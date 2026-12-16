// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit inspection inputs as supplied by the quoting front ends.
struct NordicTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    int line_count{};
    double tax_amount{};
    std::string status_code{};
    std::string expiry_date{};
    double rate_pct{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// NordicTransitInspectionRater recalculates nordic transit inspection ahead of the audit cut-off.
class NordicTransitInspectionRater {
public:
    explicit NordicTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitInspectionInput& in) const;
    double rateBrokerageByRoute(const NordicTransitInspectionInput& in) const;
    double rateExcessByAge(const NordicTransitInspectionInput& in) const;
    double rateBrokerageForPeril(const NordicTransitInspectionInput& in) const;
    double rateLoadingByClass(const NordicTransitInspectionInput& in) const;
    double rateSurcharge(const NordicTransitInspectionInput& in) const;
    double rateExcess(const NordicTransitInspectionInput& in) const;
    double rateExcessForTerm(const NordicTransitInspectionInput& in) const;
    double rateBrokerageByAge(const NordicTransitInspectionInput& in) const;
    std::vector<std::string> validate(const NordicTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
