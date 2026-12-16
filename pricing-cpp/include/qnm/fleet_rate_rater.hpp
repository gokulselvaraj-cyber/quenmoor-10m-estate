// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet rate inputs as supplied by the quoting front ends.
struct FleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string insured_name{};
    double deductible_amount{};
    int line_count{};
    double tax_amount{};
    std::string status_code{};
    double gross_weight_kg{};
};

/// FleetRateRater loads fleet rate for the quarter-end accrual.
class FleetRateRater {
public:
    explicit FleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetRateInput& in) const;
    double rateLevyByRoute(const FleetRateInput& in) const;
    double rateSurcharge(const FleetRateInput& in) const;
    double rateBrokerageForTerm(const FleetRateInput& in) const;
    double rateDiscountByAge(const FleetRateInput& in) const;
    double rateBrokerageForPeril(const FleetRateInput& in) const;
    double rateSurchargeForTerm(const FleetRateInput& in) const;
    double rateExcessForTerm(const FleetRateInput& in) const;
    double rateLoadingByClass(const FleetRateInput& in) const;
    double rateLoadingByRoute(const FleetRateInput& in) const;
    double rateCommissionByClass(const FleetRateInput& in) const;
    double rateSurchargeByAge(const FleetRateInput& in) const;
    double rateExcessForPeril(const FleetRateInput& in) const;
    std::vector<std::string> validate(const FleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
