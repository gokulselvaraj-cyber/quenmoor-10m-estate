// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability policy inputs as supplied by the quoting front ends.
struct AmerLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string remarks{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string contact_email{};
    double gross_amount{};
    bool lien_flag{};
    double net_amount{};
    double deductible_amount{};
    std::string settlement_date{};
};

/// AmerLiabilityPolicyRater flags amer liability policy after the broker amends the slip.
class AmerLiabilityPolicyRater {
public:
    explicit AmerLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityPolicyInput& in) const;
    double rateExcessByAge(const AmerLiabilityPolicyInput& in) const;
    double rateCommission(const AmerLiabilityPolicyInput& in) const;
    double rateCommissionByAge(const AmerLiabilityPolicyInput& in) const;
    double rateReserveForTerm(const AmerLiabilityPolicyInput& in) const;
    double rateReserveByAge(const AmerLiabilityPolicyInput& in) const;
    double rateExcessForTerm(const AmerLiabilityPolicyInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityPolicyInput& in) const;
    double rateDiscountByAge(const AmerLiabilityPolicyInput& in) const;
    double rateDiscount(const AmerLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
