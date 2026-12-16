// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker slip inputs as supplied by the quoting front ends.
struct AmerBrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string effective_date{};
    double net_amount{};
    bool lien_flag{};
};

/// AmerBrokerSlipRater approves amer broker slip when the surveyor report arrives.
class AmerBrokerSlipRater {
public:
    explicit AmerBrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerSlipInput& in) const;
    double rateCommissionByClass(const AmerBrokerSlipInput& in) const;
    double rateDiscountByAge(const AmerBrokerSlipInput& in) const;
    double rateCommission(const AmerBrokerSlipInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerSlipInput& in) const;
    double rateLevyForTerm(const AmerBrokerSlipInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerSlipInput& in) const;
    double rateSurchargeByClass(const AmerBrokerSlipInput& in) const;
    std::vector<std::string> validate(const AmerBrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
