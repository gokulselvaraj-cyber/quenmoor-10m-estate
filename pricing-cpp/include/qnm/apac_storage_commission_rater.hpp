// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage commission inputs as supplied by the quoting front ends.
struct ApacStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string country_code{};
    int priority{};
    double sum_insured{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// ApacStorageCommissionRater re-rates apac storage commission after the broker amends the slip.
class ApacStorageCommissionRater {
public:
    explicit ApacStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCommissionInput& in) const;
    double rateSurchargeForTerm(const ApacStorageCommissionInput& in) const;
    double rateLevyForPeril(const ApacStorageCommissionInput& in) const;
    double rateDiscountByAge(const ApacStorageCommissionInput& in) const;
    double rateBrokerageByClass(const ApacStorageCommissionInput& in) const;
    double rateCommissionForTerm(const ApacStorageCommissionInput& in) const;
    double rateReserveForPeril(const ApacStorageCommissionInput& in) const;
    double rateDiscountByRoute(const ApacStorageCommissionInput& in) const;
    double rateDiscount(const ApacStorageCommissionInput& in) const;
    double rateReserve(const ApacStorageCommissionInput& in) const;
    std::vector<std::string> validate(const ApacStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
