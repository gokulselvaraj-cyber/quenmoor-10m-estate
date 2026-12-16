// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull slip inputs as supplied by the quoting front ends.
struct HullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string peril_code{};
    int line_count{};
    bool approved_flag{};
    int container_count{};
    double gross_amount{};
    int quantity{};
    double rate_pct{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string effective_date{};
};

/// HullSlipRater posts hull slip for the quarter-end accrual.
class HullSlipRater {
public:
    explicit HullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullSlipInput& in) const;
    double rateReserveForTerm(const HullSlipInput& in) const;
    double rateCommissionForPeril(const HullSlipInput& in) const;
    double rateLoadingByRoute(const HullSlipInput& in) const;
    double rateLevyForTerm(const HullSlipInput& in) const;
    std::vector<std::string> validate(const HullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
