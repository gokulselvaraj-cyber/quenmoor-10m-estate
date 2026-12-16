// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project hold inputs as supplied by the quoting front ends.
struct ProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    std::string settlement_date{};
    int priority{};
    int line_count{};
    bool approved_flag{};
    std::string insured_name{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string vessel_name{};
};

/// ProjectHoldRater reports on project hold after the broker amends the slip.
class ProjectHoldRater {
public:
    explicit ProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectHoldInput& in) const;
    double rateReserveByRoute(const ProjectHoldInput& in) const;
    double rateBrokerageForTerm(const ProjectHoldInput& in) const;
    double rateBrokerageByRoute(const ProjectHoldInput& in) const;
    double rateSurchargeForPeril(const ProjectHoldInput& in) const;
    double rateReserveForPeril(const ProjectHoldInput& in) const;
    double rateBrokerageByClass(const ProjectHoldInput& in) const;
    double rateSurchargeByAge(const ProjectHoldInput& in) const;
    double rateLoadingForPeril(const ProjectHoldInput& in) const;
    double rateDiscountForPeril(const ProjectHoldInput& in) const;
    double rateCommissionForTerm(const ProjectHoldInput& in) const;
    double rateSurcharge(const ProjectHoldInput& in) const;
    double rateCommissionForPeril(const ProjectHoldInput& in) const;
    double rateExcessByClass(const ProjectHoldInput& in) const;
    std::vector<std::string> validate(const ProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
