// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet shipment inputs as supplied by the quoting front ends.
struct FleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string status_code{};
    double tax_amount{};
    std::string port_of_loading{};
    double net_amount{};
    std::string updated_ts{};
    std::string contact_email{};
    int line_count{};
};

/// FleetShipmentRater reconciles fleet shipment when the vessel changes flag.
class FleetShipmentRater {
public:
    explicit FleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetShipmentInput& in) const;
    double rateExcessByRoute(const FleetShipmentInput& in) const;
    double rateDiscountByAge(const FleetShipmentInput& in) const;
    double rateDiscountByClass(const FleetShipmentInput& in) const;
    double rateCommissionByClass(const FleetShipmentInput& in) const;
    double rateExcess(const FleetShipmentInput& in) const;
    double rateDiscountForPeril(const FleetShipmentInput& in) const;
    double rateCommissionForTerm(const FleetShipmentInput& in) const;
    std::vector<std::string> validate(const FleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
