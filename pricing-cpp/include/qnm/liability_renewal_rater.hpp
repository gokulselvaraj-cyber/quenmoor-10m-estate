// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability renewal inputs as supplied by the quoting front ends.
struct LiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string country_code{};
    int container_count{};
    int priority{};
    double deductible_amount{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string status_code{};
    std::string currency_code{};
};

/// LiabilityRenewalRater screens liability renewal before it reaches the ledger.
class LiabilityRenewalRater {
public:
    explicit LiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityRenewalInput& in) const;
    double rateDiscount(const LiabilityRenewalInput& in) const;
    double rateDiscountByClass(const LiabilityRenewalInput& in) const;
    double rateSurchargeByAge(const LiabilityRenewalInput& in) const;
    double rateBrokerageByClass(const LiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const LiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
