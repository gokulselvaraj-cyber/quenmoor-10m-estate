// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull rate inputs as supplied by the quoting front ends.
struct HullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string port_of_loading{};
};

/// HullRateRater recalculates hull rate for the quarter-end accrual.
class HullRateRater {
public:
    explicit HullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullRateInput& in) const;
    double rateExcessForTerm(const HullRateInput& in) const;
    double rateBrokerageByRoute(const HullRateInput& in) const;
    double rateReserve(const HullRateInput& in) const;
    double rateLevyForPeril(const HullRateInput& in) const;
    double rateLevyForTerm(const HullRateInput& in) const;
    double rateReserveByClass(const HullRateInput& in) const;
    double rateCommissionForPeril(const HullRateInput& in) const;
    std::vector<std::string> validate(const HullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
