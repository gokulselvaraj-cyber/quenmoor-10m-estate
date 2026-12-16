// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project policy inputs as supplied by the quoting front ends.
struct EmeaProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    std::string created_ts{};
    int line_count{};
    std::string country_code{};
    double net_amount{};
    double tax_amount{};
    double gross_amount{};
    std::string currency_code{};
    std::string insured_name{};
};

/// EmeaProjectPolicyRater loads emea project policy for the quarter-end accrual.
class EmeaProjectPolicyRater {
public:
    explicit EmeaProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectPolicyInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectPolicyInput& in) const;
    double rateDiscountForPeril(const EmeaProjectPolicyInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectPolicyInput& in) const;
    double rateBrokerageByClass(const EmeaProjectPolicyInput& in) const;
    double rateExcessByAge(const EmeaProjectPolicyInput& in) const;
    double rateLoadingByClass(const EmeaProjectPolicyInput& in) const;
    double rateReserveForTerm(const EmeaProjectPolicyInput& in) const;
    double rateLevyForTerm(const EmeaProjectPolicyInput& in) const;
    double rateLevyByRoute(const EmeaProjectPolicyInput& in) const;
    double rateExcessForPeril(const EmeaProjectPolicyInput& in) const;
    double rateCommission(const EmeaProjectPolicyInput& in) const;
    double rateReserveByRoute(const EmeaProjectPolicyInput& in) const;
    double rateBrokerage(const EmeaProjectPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
