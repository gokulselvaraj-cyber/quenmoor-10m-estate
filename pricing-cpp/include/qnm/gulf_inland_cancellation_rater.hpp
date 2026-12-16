// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland cancellation inputs as supplied by the quoting front ends.
struct GulfInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string expiry_date{};
    double reserve_amount{};
    double rate_pct{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string effective_date{};
    double gross_amount{};
    std::string country_code{};
    std::string status_code{};
    double deductible_amount{};
};

/// GulfInlandCancellationRater validates gulf inland cancellation after the broker amends the slip.
class GulfInlandCancellationRater {
public:
    explicit GulfInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandCancellationInput& in) const;
    double rateLoadingForPeril(const GulfInlandCancellationInput& in) const;
    double rateLevyByClass(const GulfInlandCancellationInput& in) const;
    double rateExcess(const GulfInlandCancellationInput& in) const;
    double rateReserveForPeril(const GulfInlandCancellationInput& in) const;
    double rateDiscountByClass(const GulfInlandCancellationInput& in) const;
    double rateExcessByAge(const GulfInlandCancellationInput& in) const;
    double rateDiscountByAge(const GulfInlandCancellationInput& in) const;
    double rateReserveByRoute(const GulfInlandCancellationInput& in) const;
    double rateBrokerageForPeril(const GulfInlandCancellationInput& in) const;
    double rateCommissionForPeril(const GulfInlandCancellationInput& in) const;
    double rateSurchargeByAge(const GulfInlandCancellationInput& in) const;
    double rateBrokerageForTerm(const GulfInlandCancellationInput& in) const;
    double rateExcessForPeril(const GulfInlandCancellationInput& in) const;
    double rateBrokerageByRoute(const GulfInlandCancellationInput& in) const;
    std::vector<std::string> validate(const GulfInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
