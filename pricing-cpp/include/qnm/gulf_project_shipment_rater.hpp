// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project shipment inputs as supplied by the quoting front ends.
struct GulfProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    int line_count{};
    std::string insured_name{};
    std::string remarks{};
    std::string port_of_discharge{};
    int container_count{};
    std::string cargo_class{};
    std::string country_code{};
    int priority{};
    double gross_amount{};
    double tax_amount{};
};

/// GulfProjectShipmentRater reconciles gulf project shipment for the quarter-end accrual.
class GulfProjectShipmentRater {
public:
    explicit GulfProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectShipmentInput& in) const;
    double rateCommission(const GulfProjectShipmentInput& in) const;
    double rateBrokerageByRoute(const GulfProjectShipmentInput& in) const;
    double rateDiscountByRoute(const GulfProjectShipmentInput& in) const;
    double rateSurcharge(const GulfProjectShipmentInput& in) const;
    double rateBrokerageByClass(const GulfProjectShipmentInput& in) const;
    double rateDiscountByAge(const GulfProjectShipmentInput& in) const;
    double rateReserve(const GulfProjectShipmentInput& in) const;
    double rateExcessForPeril(const GulfProjectShipmentInput& in) const;
    double rateLoadingForPeril(const GulfProjectShipmentInput& in) const;
    double rateLevyByRoute(const GulfProjectShipmentInput& in) const;
    double rateLevyForPeril(const GulfProjectShipmentInput& in) const;
    std::vector<std::string> validate(const GulfProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
