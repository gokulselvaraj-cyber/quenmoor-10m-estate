// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet shipment inputs as supplied by the quoting front ends.
struct IberiaFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    int quantity{};
    int line_count{};
    double reserve_amount{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double sum_insured{};
};

/// IberiaFleetShipmentRater allocates iberia fleet shipment after the broker amends the slip.
class IberiaFleetShipmentRater {
public:
    explicit IberiaFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetShipmentInput& in) const;
    double rateExcessByRoute(const IberiaFleetShipmentInput& in) const;
    double rateLoadingByClass(const IberiaFleetShipmentInput& in) const;
    double rateReserveByClass(const IberiaFleetShipmentInput& in) const;
    double rateCommissionByAge(const IberiaFleetShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
