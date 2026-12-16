// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker lineslip inputs as supplied by the quoting front ends.
struct AmerBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    double gross_amount{};
    double rate_pct{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    int container_count{};
    std::string effective_date{};
};

/// AmerBrokerLineslipRater reports on amer broker lineslip after the broker amends the slip.
class AmerBrokerLineslipRater {
public:
    explicit AmerBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerLineslipInput& in) const;
    double rateExcessByClass(const AmerBrokerLineslipInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerLineslipInput& in) const;
    double rateCommissionForTerm(const AmerBrokerLineslipInput& in) const;
    double rateDiscountForTerm(const AmerBrokerLineslipInput& in) const;
    double rateReserveForTerm(const AmerBrokerLineslipInput& in) const;
    double rateBrokerage(const AmerBrokerLineslipInput& in) const;
    double rateDiscountByRoute(const AmerBrokerLineslipInput& in) const;
    double rateSurchargeByClass(const AmerBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const AmerBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
