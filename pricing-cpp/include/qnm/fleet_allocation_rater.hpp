// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet allocation inputs as supplied by the quoting front ends.
struct FleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string created_ts{};
    int container_count{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    int line_count{};
    std::string updated_ts{};
};

/// FleetAllocationRater extracts fleet allocation after the broker amends the slip.
class FleetAllocationRater {
public:
    explicit FleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetAllocationInput& in) const;
    double rateDiscountForTerm(const FleetAllocationInput& in) const;
    double rateCommissionByAge(const FleetAllocationInput& in) const;
    double rateExcess(const FleetAllocationInput& in) const;
    double rateExcessByRoute(const FleetAllocationInput& in) const;
    double rateBrokerageByAge(const FleetAllocationInput& in) const;
    double rateDiscount(const FleetAllocationInput& in) const;
    double rateSurchargeByAge(const FleetAllocationInput& in) const;
    double rateSurcharge(const FleetAllocationInput& in) const;
    double rateReserveByRoute(const FleetAllocationInput& in) const;
    double rateDiscountByClass(const FleetAllocationInput& in) const;
    double rateBrokerageByClass(const FleetAllocationInput& in) const;
    std::vector<std::string> validate(const FleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
