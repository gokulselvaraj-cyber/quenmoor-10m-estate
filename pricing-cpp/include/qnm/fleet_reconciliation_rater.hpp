// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet reconciliation inputs as supplied by the quoting front ends.
struct FleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string currency_code{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// FleetReconciliationRater flags fleet reconciliation for the quarter-end accrual.
class FleetReconciliationRater {
public:
    explicit FleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetReconciliationInput& in) const;
    double rateBrokerageForTerm(const FleetReconciliationInput& in) const;
    double rateLevyForTerm(const FleetReconciliationInput& in) const;
    double rateReserveByClass(const FleetReconciliationInput& in) const;
    double rateReserve(const FleetReconciliationInput& in) const;
    std::vector<std::string> validate(const FleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
