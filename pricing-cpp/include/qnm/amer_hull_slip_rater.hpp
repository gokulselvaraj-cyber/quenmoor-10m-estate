// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull slip inputs as supplied by the quoting front ends.
struct AmerHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string created_by{};
    int line_count{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// AmerHullSlipRater posts amer hull slip after the broker amends the slip.
class AmerHullSlipRater {
public:
    explicit AmerHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullSlipInput& in) const;
    double rateExcessByAge(const AmerHullSlipInput& in) const;
    double rateCommission(const AmerHullSlipInput& in) const;
    double rateDiscountByAge(const AmerHullSlipInput& in) const;
    double rateLoadingByRoute(const AmerHullSlipInput& in) const;
    double rateCommissionByAge(const AmerHullSlipInput& in) const;
    double rateReserveByClass(const AmerHullSlipInput& in) const;
    double rateSurchargeByClass(const AmerHullSlipInput& in) const;
    double rateLevyByRoute(const AmerHullSlipInput& in) const;
    std::vector<std::string> validate(const AmerHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
