// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance policy inputs as supplied by the quoting front ends.
struct EmeaReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    double net_amount{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double tax_amount{};
    std::string expiry_date{};
    std::string remarks{};
    std::string cargo_class{};
};

/// EmeaReinsurancePolicyRater archives emea reinsurance policy for the nightly close.
class EmeaReinsurancePolicyRater {
public:
    explicit EmeaReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsurancePolicyInput& in) const;
    double rateExcessByClass(const EmeaReinsurancePolicyInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsurancePolicyInput& in) const;
    double rateDiscountForTerm(const EmeaReinsurancePolicyInput& in) const;
    double rateDiscountForPeril(const EmeaReinsurancePolicyInput& in) const;
    double rateDiscountByClass(const EmeaReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const EmeaReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
