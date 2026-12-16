// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet slip inputs as supplied by the quoting front ends.
struct ApacFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    double net_amount{};
    std::string insured_name{};
    double tax_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string status_code{};
};

/// ApacFleetSlipRater re-rates apac fleet slip after the broker amends the slip.
class ApacFleetSlipRater {
public:
    explicit ApacFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetSlipInput& in) const;
    double rateReserve(const ApacFleetSlipInput& in) const;
    double rateBrokerageByRoute(const ApacFleetSlipInput& in) const;
    double rateExcessForTerm(const ApacFleetSlipInput& in) const;
    double rateBrokerageByClass(const ApacFleetSlipInput& in) const;
    std::vector<std::string> validate(const ApacFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
