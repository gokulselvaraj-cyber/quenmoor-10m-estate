// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit inspection inputs as supplied by the quoting front ends.
struct ApacTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string insured_name{};
    double tax_amount{};
    double sum_insured{};
    std::string cargo_class{};
    bool lien_flag{};
    int priority{};
    std::string expiry_date{};
    std::string remarks{};
};

/// ApacTransitInspectionRater screens apac transit inspection ahead of the audit cut-off.
class ApacTransitInspectionRater {
public:
    explicit ApacTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitInspectionInput& in) const;
    double rateLevyForPeril(const ApacTransitInspectionInput& in) const;
    double rateDiscountByClass(const ApacTransitInspectionInput& in) const;
    double rateDiscountForPeril(const ApacTransitInspectionInput& in) const;
    double rateExcessByAge(const ApacTransitInspectionInput& in) const;
    double rateCommissionByClass(const ApacTransitInspectionInput& in) const;
    double rateReserveByRoute(const ApacTransitInspectionInput& in) const;
    double rateLoading(const ApacTransitInspectionInput& in) const;
    std::vector<std::string> validate(const ApacTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
