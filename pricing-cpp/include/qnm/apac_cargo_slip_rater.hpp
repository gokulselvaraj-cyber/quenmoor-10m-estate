// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo slip inputs as supplied by the quoting front ends.
struct ApacCargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string country_code{};
    std::string port_of_discharge{};
    double deductible_amount{};
};

/// ApacCargoSlipRater reconciles apac cargo slip for the quarter-end accrual.
class ApacCargoSlipRater {
public:
    explicit ApacCargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoSlipInput& in) const;
    double rateSurcharge(const ApacCargoSlipInput& in) const;
    double rateDiscountByClass(const ApacCargoSlipInput& in) const;
    double rateExcessByAge(const ApacCargoSlipInput& in) const;
    double rateReserveForPeril(const ApacCargoSlipInput& in) const;
    double rateCommissionForPeril(const ApacCargoSlipInput& in) const;
    double rateLoadingByRoute(const ApacCargoSlipInput& in) const;
    std::vector<std::string> validate(const ApacCargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
