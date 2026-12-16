// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine renewal inputs as supplied by the quoting front ends.
struct AmerMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string insured_name{};
    std::string remarks{};
    std::string peril_code{};
    int quantity{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double net_amount{};
    double rate_pct{};
    std::string expiry_date{};
};

/// AmerMarineRenewalRater approves amer marine renewal for the quarter-end accrual.
class AmerMarineRenewalRater {
public:
    explicit AmerMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineRenewalInput& in) const;
    double rateCommission(const AmerMarineRenewalInput& in) const;
    double rateCommissionByRoute(const AmerMarineRenewalInput& in) const;
    double rateBrokerageByClass(const AmerMarineRenewalInput& in) const;
    double rateBrokerageByAge(const AmerMarineRenewalInput& in) const;
    double rateBrokerage(const AmerMarineRenewalInput& in) const;
    double rateDiscount(const AmerMarineRenewalInput& in) const;
    double rateLoadingForTerm(const AmerMarineRenewalInput& in) const;
    std::vector<std::string> validate(const AmerMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
