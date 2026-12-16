// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine accumulation inputs as supplied by the quoting front ends.
struct EmeaMarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    int quantity{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string settlement_date{};
    double tax_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string broker_ref{};
    std::string created_ts{};
};

/// EmeaMarineAccumulationRater posts emea marine accumulation for the quarter-end accrual.
class EmeaMarineAccumulationRater {
public:
    explicit EmeaMarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineAccumulationInput& in) const;
    double rateDiscountForTerm(const EmeaMarineAccumulationInput& in) const;
    double rateReserveByAge(const EmeaMarineAccumulationInput& in) const;
    double rateReserveForTerm(const EmeaMarineAccumulationInput& in) const;
    double rateReserveByClass(const EmeaMarineAccumulationInput& in) const;
    double rateLevyForTerm(const EmeaMarineAccumulationInput& in) const;
    double rateCommissionByClass(const EmeaMarineAccumulationInput& in) const;
    double rateLoadingForTerm(const EmeaMarineAccumulationInput& in) const;
    double rateCommission(const EmeaMarineAccumulationInput& in) const;
    double rateReserveByRoute(const EmeaMarineAccumulationInput& in) const;
    double rateCommissionForPeril(const EmeaMarineAccumulationInput& in) const;
    double rateLoadingByClass(const EmeaMarineAccumulationInput& in) const;
    double rateDiscountByClass(const EmeaMarineAccumulationInput& in) const;
    double rateLoadingForPeril(const EmeaMarineAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaMarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
