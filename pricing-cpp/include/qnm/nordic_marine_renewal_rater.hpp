// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine renewal inputs as supplied by the quoting front ends.
struct NordicMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    int container_count{};
    int priority{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// NordicMarineRenewalRater reverses nordic marine renewal ahead of the audit cut-off.
class NordicMarineRenewalRater {
public:
    explicit NordicMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineRenewalInput& in) const;
    double rateExcessByRoute(const NordicMarineRenewalInput& in) const;
    double rateExcessForPeril(const NordicMarineRenewalInput& in) const;
    double rateCommissionByRoute(const NordicMarineRenewalInput& in) const;
    double rateDiscountForPeril(const NordicMarineRenewalInput& in) const;
    std::vector<std::string> validate(const NordicMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
