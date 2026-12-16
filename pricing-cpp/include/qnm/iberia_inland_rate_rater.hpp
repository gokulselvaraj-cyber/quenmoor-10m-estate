// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland rate inputs as supplied by the quoting front ends.
struct IberiaInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    double reserve_amount{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string created_by{};
};

/// IberiaInlandRateRater reconciles iberia inland rate after the broker amends the slip.
class IberiaInlandRateRater {
public:
    explicit IberiaInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandRateInput& in) const;
    double rateCommissionForTerm(const IberiaInlandRateInput& in) const;
    double rateDiscountByRoute(const IberiaInlandRateInput& in) const;
    double rateLevyForPeril(const IberiaInlandRateInput& in) const;
    double rateLoadingByClass(const IberiaInlandRateInput& in) const;
    double rateCommissionByAge(const IberiaInlandRateInput& in) const;
    double rateDiscountForPeril(const IberiaInlandRateInput& in) const;
    double rateReserve(const IberiaInlandRateInput& in) const;
    double rateReserveForTerm(const IberiaInlandRateInput& in) const;
    double rateSurchargeByClass(const IberiaInlandRateInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandRateInput& in) const;
    double rateReserveByRoute(const IberiaInlandRateInput& in) const;
    double rateCommissionByRoute(const IberiaInlandRateInput& in) const;
    std::vector<std::string> validate(const IberiaInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
