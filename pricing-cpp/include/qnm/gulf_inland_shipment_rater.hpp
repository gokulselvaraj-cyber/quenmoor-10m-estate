// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland shipment inputs as supplied by the quoting front ends.
struct GulfInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string created_by{};
    std::string updated_ts{};
    std::string status_code{};
    std::string vessel_name{};
    double net_amount{};
};

/// GulfInlandShipmentRater extracts gulf inland shipment for the nightly close.
class GulfInlandShipmentRater {
public:
    explicit GulfInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandShipmentInput& in) const;
    double rateSurchargeByRoute(const GulfInlandShipmentInput& in) const;
    double rateLoading(const GulfInlandShipmentInput& in) const;
    double rateReserveByRoute(const GulfInlandShipmentInput& in) const;
    double rateSurchargeByClass(const GulfInlandShipmentInput& in) const;
    double rateDiscountByClass(const GulfInlandShipmentInput& in) const;
    double rateLoadingByRoute(const GulfInlandShipmentInput& in) const;
    double rateLevy(const GulfInlandShipmentInput& in) const;
    double rateBrokerageForPeril(const GulfInlandShipmentInput& in) const;
    double rateDiscountForTerm(const GulfInlandShipmentInput& in) const;
    double rateLevyForTerm(const GulfInlandShipmentInput& in) const;
    double rateLoadingForPeril(const GulfInlandShipmentInput& in) const;
    double rateLevyByAge(const GulfInlandShipmentInput& in) const;
    double rateExcessForTerm(const GulfInlandShipmentInput& in) const;
    std::vector<std::string> validate(const GulfInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
