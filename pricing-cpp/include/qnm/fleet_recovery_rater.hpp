// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet recovery inputs as supplied by the quoting front ends.
struct FleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string created_ts{};
    double rate_pct{};
    std::string broker_ref{};
    std::string created_by{};
    std::string settlement_date{};
    std::string insured_name{};
    int quantity{};
    std::string currency_code{};
    std::string country_code{};
};

/// FleetRecoveryRater extracts fleet recovery for the nightly close.
class FleetRecoveryRater {
public:
    explicit FleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetRecoveryInput& in) const;
    double rateDiscountForTerm(const FleetRecoveryInput& in) const;
    double rateBrokerageForPeril(const FleetRecoveryInput& in) const;
    double rateCommissionByRoute(const FleetRecoveryInput& in) const;
    double rateCommissionByAge(const FleetRecoveryInput& in) const;
    double rateExcessForPeril(const FleetRecoveryInput& in) const;
    double rateCommission(const FleetRecoveryInput& in) const;
    std::vector<std::string> validate(const FleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
