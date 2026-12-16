// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet limit inputs as supplied by the quoting front ends.
struct FleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string country_code{};
    int quantity{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string currency_code{};
};

/// FleetLimitRater recalculates fleet limit after the broker amends the slip.
class FleetLimitRater {
public:
    explicit FleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetLimitInput& in) const;
    double rateCommissionForPeril(const FleetLimitInput& in) const;
    double rateLoadingForTerm(const FleetLimitInput& in) const;
    double rateDiscountByClass(const FleetLimitInput& in) const;
    double rateDiscountByRoute(const FleetLimitInput& in) const;
    double rateExcess(const FleetLimitInput& in) const;
    double rateDiscountByAge(const FleetLimitInput& in) const;
    double rateLevyByClass(const FleetLimitInput& in) const;
    double rateReserveForTerm(const FleetLimitInput& in) const;
    double rateCommission(const FleetLimitInput& in) const;
    double rateBrokerageForPeril(const FleetLimitInput& in) const;
    double rateSurchargeForTerm(const FleetLimitInput& in) const;
    double rateBrokerage(const FleetLimitInput& in) const;
    double rateExcessByClass(const FleetLimitInput& in) const;
    std::vector<std::string> validate(const FleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
