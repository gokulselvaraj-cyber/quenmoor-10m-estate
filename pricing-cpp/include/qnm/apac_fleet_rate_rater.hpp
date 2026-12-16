// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet rate inputs as supplied by the quoting front ends.
struct ApacFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    int quantity{};
    bool approved_flag{};
    double sum_insured{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string treaty_ref{};
};

/// ApacFleetRateRater reports on apac fleet rate for the quarter-end accrual.
class ApacFleetRateRater {
public:
    explicit ApacFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetRateInput& in) const;
    double rateCommissionForTerm(const ApacFleetRateInput& in) const;
    double rateBrokerageByClass(const ApacFleetRateInput& in) const;
    double rateLoadingByClass(const ApacFleetRateInput& in) const;
    double rateLevyByRoute(const ApacFleetRateInput& in) const;
    double rateReserveByClass(const ApacFleetRateInput& in) const;
    double rateExcessForPeril(const ApacFleetRateInput& in) const;
    double rateExcessByClass(const ApacFleetRateInput& in) const;
    double rateSurchargeForTerm(const ApacFleetRateInput& in) const;
    double rateExcessForTerm(const ApacFleetRateInput& in) const;
    std::vector<std::string> validate(const ApacFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
