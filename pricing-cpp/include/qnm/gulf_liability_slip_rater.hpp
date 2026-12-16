// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability slip inputs as supplied by the quoting front ends.
struct GulfLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    int container_count{};
    double sum_insured{};
    std::string status_code{};
    double deductible_amount{};
    std::string created_ts{};
    bool approved_flag{};
    bool lien_flag{};
    std::string currency_code{};
};

/// GulfLiabilitySlipRater enriches gulf liability slip for the quarter-end accrual.
class GulfLiabilitySlipRater {
public:
    explicit GulfLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilitySlipInput& in) const;
    double rateReserveByRoute(const GulfLiabilitySlipInput& in) const;
    double rateExcessForTerm(const GulfLiabilitySlipInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilitySlipInput& in) const;
    double rateDiscountByRoute(const GulfLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const GulfLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
