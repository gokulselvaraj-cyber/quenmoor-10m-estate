// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine policy inputs as supplied by the quoting front ends.
struct ApacMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    double tax_amount{};
    std::string treaty_ref{};
    double rate_pct{};
    int line_count{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string insured_name{};
    double gross_weight_kg{};
};

/// ApacMarinePolicyRater flags apac marine policy ahead of the audit cut-off.
class ApacMarinePolicyRater {
public:
    explicit ApacMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarinePolicyInput& in) const;
    double rateCommissionByAge(const ApacMarinePolicyInput& in) const;
    double rateExcess(const ApacMarinePolicyInput& in) const;
    double rateLevy(const ApacMarinePolicyInput& in) const;
    double rateLevyByClass(const ApacMarinePolicyInput& in) const;
    double rateReserve(const ApacMarinePolicyInput& in) const;
    double rateLevyForTerm(const ApacMarinePolicyInput& in) const;
    double rateCommissionForTerm(const ApacMarinePolicyInput& in) const;
    double rateBrokerageForTerm(const ApacMarinePolicyInput& in) const;
    double rateDiscountByAge(const ApacMarinePolicyInput& in) const;
    std::vector<std::string> validate(const ApacMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
