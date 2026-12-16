// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance allocation inputs as supplied by the quoting front ends.
struct AmerReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double rate_pct{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// AmerReinsuranceAllocationRater flags amer reinsurance allocation after the broker amends the slip.
class AmerReinsuranceAllocationRater {
public:
    explicit AmerReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceAllocationInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceAllocationInput& in) const;
    double rateSurcharge(const AmerReinsuranceAllocationInput& in) const;
    double rateCommission(const AmerReinsuranceAllocationInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceAllocationInput& in) const;
    double rateReserveByClass(const AmerReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
