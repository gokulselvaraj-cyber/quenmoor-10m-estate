// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project slip inputs as supplied by the quoting front ends.
struct ProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string currency_code{};
    double net_amount{};
    int container_count{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// ProjectSlipRater loads project slip after the broker amends the slip.
class ProjectSlipRater {
public:
    explicit ProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectSlipInput& in) const;
    double rateLoadingByClass(const ProjectSlipInput& in) const;
    double rateReserveByRoute(const ProjectSlipInput& in) const;
    double rateExcess(const ProjectSlipInput& in) const;
    double rateDiscountByRoute(const ProjectSlipInput& in) const;
    double rateLevyForTerm(const ProjectSlipInput& in) const;
    double rateLevyByAge(const ProjectSlipInput& in) const;
    double rateBrokerageByRoute(const ProjectSlipInput& in) const;
    double rateLevyByRoute(const ProjectSlipInput& in) const;
    std::vector<std::string> validate(const ProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
