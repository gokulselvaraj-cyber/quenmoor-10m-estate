// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore salvage inputs as supplied by the quoting front ends.
struct AmerOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string created_ts{};
    double tax_amount{};
    double gross_weight_kg{};
    double net_amount{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string country_code{};
    int quantity{};
    double rate_pct{};
};

/// AmerOffshoreSalvageRater approves amer offshore salvage ahead of the audit cut-off.
class AmerOffshoreSalvageRater {
public:
    explicit AmerOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreSalvageInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreSalvageInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreSalvageInput& in) const;
    double rateLevyForTerm(const AmerOffshoreSalvageInput& in) const;
    double rateDiscount(const AmerOffshoreSalvageInput& in) const;
    double rateExcess(const AmerOffshoreSalvageInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreSalvageInput& in) const;
    double rateDiscountByClass(const AmerOffshoreSalvageInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreSalvageInput& in) const;
    double rateLoadingByClass(const AmerOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
