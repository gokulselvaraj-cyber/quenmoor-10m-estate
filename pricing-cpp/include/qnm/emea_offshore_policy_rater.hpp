// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore policy inputs as supplied by the quoting front ends.
struct EmeaOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    int quantity{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double rate_pct{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// EmeaOffshorePolicyRater screens emea offshore policy when the surveyor report arrives.
class EmeaOffshorePolicyRater {
public:
    explicit EmeaOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshorePolicyInput& in) const;
    double rateLevyByRoute(const EmeaOffshorePolicyInput& in) const;
    double rateLoadingForTerm(const EmeaOffshorePolicyInput& in) const;
    double rateReserveByRoute(const EmeaOffshorePolicyInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshorePolicyInput& in) const;
    double rateExcessByClass(const EmeaOffshorePolicyInput& in) const;
    double rateDiscountByAge(const EmeaOffshorePolicyInput& in) const;
    double rateBrokerage(const EmeaOffshorePolicyInput& in) const;
    double rateSurchargeByAge(const EmeaOffshorePolicyInput& in) const;
    double rateExcess(const EmeaOffshorePolicyInput& in) const;
    double rateExcessByRoute(const EmeaOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const EmeaOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
