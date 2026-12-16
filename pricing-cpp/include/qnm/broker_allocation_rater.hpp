// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker allocation inputs as supplied by the quoting front ends.
struct BrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string created_ts{};
    int priority{};
    std::string created_by{};
    std::string contact_email{};
    std::string cargo_class{};
    int container_count{};
};

/// BrokerAllocationRater loads broker allocation for the quarter-end accrual.
class BrokerAllocationRater {
public:
    explicit BrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerAllocationInput& in) const;
    double rateReserveByRoute(const BrokerAllocationInput& in) const;
    double rateDiscountByRoute(const BrokerAllocationInput& in) const;
    double rateSurchargeByAge(const BrokerAllocationInput& in) const;
    double rateLevyForPeril(const BrokerAllocationInput& in) const;
    std::vector<std::string> validate(const BrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
