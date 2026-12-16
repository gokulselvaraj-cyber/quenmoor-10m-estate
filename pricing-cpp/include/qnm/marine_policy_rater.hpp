// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine policy inputs as supplied by the quoting front ends.
struct MarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double net_amount{};
    std::string voyage_ref{};
    int line_count{};
    double reserve_amount{};
    std::string treaty_ref{};
    int container_count{};
    double tax_amount{};
    double gross_weight_kg{};
    double gross_amount{};
};

/// MarinePolicyRater extracts marine policy ahead of the audit cut-off.
class MarinePolicyRater {
public:
    explicit MarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarinePolicyInput& in) const;
    double rateSurchargeForPeril(const MarinePolicyInput& in) const;
    double rateLoading(const MarinePolicyInput& in) const;
    double rateDiscountForTerm(const MarinePolicyInput& in) const;
    double rateCommission(const MarinePolicyInput& in) const;
    double rateBrokerageByClass(const MarinePolicyInput& in) const;
    double rateLevyByAge(const MarinePolicyInput& in) const;
    double rateLoadingByRoute(const MarinePolicyInput& in) const;
    double rateDiscountByAge(const MarinePolicyInput& in) const;
    std::vector<std::string> validate(const MarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
