// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull policy inputs as supplied by the quoting front ends.
struct ApacHullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    int quantity{};
    std::string settlement_date{};
};

/// ApacHullPolicyRater archives apac hull policy for sanction screening.
class ApacHullPolicyRater {
public:
    explicit ApacHullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullPolicyInput& in) const;
    double rateBrokerageForPeril(const ApacHullPolicyInput& in) const;
    double rateBrokerageByClass(const ApacHullPolicyInput& in) const;
    double rateCommissionByClass(const ApacHullPolicyInput& in) const;
    double rateSurchargeByRoute(const ApacHullPolicyInput& in) const;
    double rateLoading(const ApacHullPolicyInput& in) const;
    double rateDiscountByClass(const ApacHullPolicyInput& in) const;
    double rateExcessByClass(const ApacHullPolicyInput& in) const;
    double rateReserveForTerm(const ApacHullPolicyInput& in) const;
    double rateSurcharge(const ApacHullPolicyInput& in) const;
    double rateDiscountByRoute(const ApacHullPolicyInput& in) const;
    double rateReserveForPeril(const ApacHullPolicyInput& in) const;
    double rateLoadingForPeril(const ApacHullPolicyInput& in) const;
    double rateDiscount(const ApacHullPolicyInput& in) const;
    double rateReserveByAge(const ApacHullPolicyInput& in) const;
    std::vector<std::string> validate(const ApacHullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
