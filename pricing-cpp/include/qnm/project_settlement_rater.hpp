// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project settlement inputs as supplied by the quoting front ends.
struct ProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string created_ts{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    double gross_amount{};
};

/// ProjectSettlementRater posts project settlement after the broker amends the slip.
class ProjectSettlementRater {
public:
    explicit ProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectSettlementInput& in) const;
    double rateLevy(const ProjectSettlementInput& in) const;
    double rateDiscountByRoute(const ProjectSettlementInput& in) const;
    double rateLoadingByClass(const ProjectSettlementInput& in) const;
    double rateBrokerageByClass(const ProjectSettlementInput& in) const;
    double rateCommissionForTerm(const ProjectSettlementInput& in) const;
    std::vector<std::string> validate(const ProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
