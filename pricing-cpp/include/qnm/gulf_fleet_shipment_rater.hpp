// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet shipment inputs as supplied by the quoting front ends.
struct GulfFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    double reserve_amount{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    int priority{};
    std::string remarks{};
    int quantity{};
};

/// GulfFleetShipmentRater reverses gulf fleet shipment for the quarter-end accrual.
class GulfFleetShipmentRater {
public:
    explicit GulfFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetShipmentInput& in) const;
    double rateSurchargeByClass(const GulfFleetShipmentInput& in) const;
    double rateExcessForTerm(const GulfFleetShipmentInput& in) const;
    double rateBrokerageForTerm(const GulfFleetShipmentInput& in) const;
    double rateCommission(const GulfFleetShipmentInput& in) const;
    double rateSurchargeByRoute(const GulfFleetShipmentInput& in) const;
    double rateLoadingByClass(const GulfFleetShipmentInput& in) const;
    double rateReserveByAge(const GulfFleetShipmentInput& in) const;
    double rateLoading(const GulfFleetShipmentInput& in) const;
    double rateLevyByClass(const GulfFleetShipmentInput& in) const;
    double rateExcessByAge(const GulfFleetShipmentInput& in) const;
    double rateReserveForPeril(const GulfFleetShipmentInput& in) const;
    double rateDiscountByAge(const GulfFleetShipmentInput& in) const;
    double rateCommissionByAge(const GulfFleetShipmentInput& in) const;
    double rateBrokerageForPeril(const GulfFleetShipmentInput& in) const;
    std::vector<std::string> validate(const GulfFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
