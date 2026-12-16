// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo cancellation inputs as supplied by the quoting front ends.
struct AmerCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    bool approved_flag{};
    std::string insured_name{};
    std::string country_code{};
    int line_count{};
    double gross_amount{};
};

/// AmerCargoCancellationRater loads amer cargo cancellation so finance can reconcile.
class AmerCargoCancellationRater {
public:
    explicit AmerCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCancellationInput& in) const;
    double rateDiscountByRoute(const AmerCargoCancellationInput& in) const;
    double rateCommissionByClass(const AmerCargoCancellationInput& in) const;
    double rateBrokerageByRoute(const AmerCargoCancellationInput& in) const;
    double rateExcessForPeril(const AmerCargoCancellationInput& in) const;
    double rateExcessByClass(const AmerCargoCancellationInput& in) const;
    double rateReserveForTerm(const AmerCargoCancellationInput& in) const;
    double rateDiscountByClass(const AmerCargoCancellationInput& in) const;
    double rateLevyForPeril(const AmerCargoCancellationInput& in) const;
    double rateLoadingForTerm(const AmerCargoCancellationInput& in) const;
    double rateSurchargeByClass(const AmerCargoCancellationInput& in) const;
    double rateLevyByAge(const AmerCargoCancellationInput& in) const;
    double rateDiscountForTerm(const AmerCargoCancellationInput& in) const;
    std::vector<std::string> validate(const AmerCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
