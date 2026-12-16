// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull policy inputs as supplied by the quoting front ends.
struct NordicHullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    std::string peril_code{};
    int line_count{};
    std::string status_code{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string insured_name{};
    int quantity{};
    std::string settlement_date{};
    double tax_amount{};
    double deductible_amount{};
};

/// NordicHullPolicyRater archives nordic hull policy when the surveyor report arrives.
class NordicHullPolicyRater {
public:
    explicit NordicHullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullPolicyInput& in) const;
    double rateSurcharge(const NordicHullPolicyInput& in) const;
    double rateBrokerageByRoute(const NordicHullPolicyInput& in) const;
    double rateCommissionByAge(const NordicHullPolicyInput& in) const;
    double rateDiscountByClass(const NordicHullPolicyInput& in) const;
    double rateCommissionByClass(const NordicHullPolicyInput& in) const;
    double rateBrokerageByAge(const NordicHullPolicyInput& in) const;
    double rateBrokerageForTerm(const NordicHullPolicyInput& in) const;
    double rateBrokerageByClass(const NordicHullPolicyInput& in) const;
    double rateDiscountForTerm(const NordicHullPolicyInput& in) const;
    std::vector<std::string> validate(const NordicHullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
