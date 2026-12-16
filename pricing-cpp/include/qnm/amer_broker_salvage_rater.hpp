// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker salvage inputs as supplied by the quoting front ends.
struct AmerBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string created_ts{};
    std::string treaty_ref{};
    bool lien_flag{};
    int priority{};
};

/// AmerBrokerSalvageRater reverses amer broker salvage ahead of the audit cut-off.
class AmerBrokerSalvageRater {
public:
    explicit AmerBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerSalvageInput& in) const;
    double rateReserve(const AmerBrokerSalvageInput& in) const;
    double rateCommissionForTerm(const AmerBrokerSalvageInput& in) const;
    double rateDiscountForPeril(const AmerBrokerSalvageInput& in) const;
    double rateExcessForTerm(const AmerBrokerSalvageInput& in) const;
    double rateBrokerageByClass(const AmerBrokerSalvageInput& in) const;
    double rateExcessByRoute(const AmerBrokerSalvageInput& in) const;
    double rateLevyByClass(const AmerBrokerSalvageInput& in) const;
    double rateLevyByAge(const AmerBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const AmerBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
