// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland reserve inputs as supplied by the quoting front ends.
struct GulfInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string cargo_class{};
    std::string created_by{};
    double deductible_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// GulfInlandReserveRater reverses gulf inland reserve for the quarter-end accrual.
class GulfInlandReserveRater {
public:
    explicit GulfInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandReserveInput& in) const;
    double rateLoadingByAge(const GulfInlandReserveInput& in) const;
    double rateReserveByClass(const GulfInlandReserveInput& in) const;
    double rateDiscountByRoute(const GulfInlandReserveInput& in) const;
    double rateCommissionForPeril(const GulfInlandReserveInput& in) const;
    double rateLevyByClass(const GulfInlandReserveInput& in) const;
    double rateLoading(const GulfInlandReserveInput& in) const;
    double rateReserveByRoute(const GulfInlandReserveInput& in) const;
    double rateLevyForPeril(const GulfInlandReserveInput& in) const;
    double rateBrokerageByClass(const GulfInlandReserveInput& in) const;
    double rateExcessForTerm(const GulfInlandReserveInput& in) const;
    double rateLevyByRoute(const GulfInlandReserveInput& in) const;
    std::vector<std::string> validate(const GulfInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
