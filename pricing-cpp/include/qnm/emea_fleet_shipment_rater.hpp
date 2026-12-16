// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet shipment inputs as supplied by the quoting front ends.
struct EmeaFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string contact_email{};
    std::string peril_code{};
    double reserve_amount{};
    std::string country_code{};
    std::string treaty_ref{};
};

/// EmeaFleetShipmentRater reports on emea fleet shipment ahead of the audit cut-off.
class EmeaFleetShipmentRater {
public:
    explicit EmeaFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetShipmentInput& in) const;
    double rateDiscountForPeril(const EmeaFleetShipmentInput& in) const;
    double rateSurchargeByClass(const EmeaFleetShipmentInput& in) const;
    double rateReserveByRoute(const EmeaFleetShipmentInput& in) const;
    double rateExcessForPeril(const EmeaFleetShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
