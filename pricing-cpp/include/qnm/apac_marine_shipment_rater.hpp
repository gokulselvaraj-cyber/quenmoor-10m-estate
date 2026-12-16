// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine shipment inputs as supplied by the quoting front ends.
struct ApacMarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
    int quantity{};
    int priority{};
};

/// ApacMarineShipmentRater posts apac marine shipment for the quarter-end accrual.
class ApacMarineShipmentRater {
public:
    explicit ApacMarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineShipmentInput& in) const;
    double rateBrokerageByAge(const ApacMarineShipmentInput& in) const;
    double rateSurchargeForTerm(const ApacMarineShipmentInput& in) const;
    double rateLevy(const ApacMarineShipmentInput& in) const;
    double rateLoadingByRoute(const ApacMarineShipmentInput& in) const;
    double rateDiscountByClass(const ApacMarineShipmentInput& in) const;
    double rateExcessByClass(const ApacMarineShipmentInput& in) const;
    double rateBrokerageForTerm(const ApacMarineShipmentInput& in) const;
    std::vector<std::string> validate(const ApacMarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
