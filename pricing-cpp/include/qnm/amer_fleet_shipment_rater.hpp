// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet shipment inputs as supplied by the quoting front ends.
struct AmerFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double exposure_amount{};
};

/// AmerFleetShipmentRater reconciles amer fleet shipment for the nightly close.
class AmerFleetShipmentRater {
public:
    explicit AmerFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetShipmentInput& in) const;
    double rateReserveForTerm(const AmerFleetShipmentInput& in) const;
    double rateSurcharge(const AmerFleetShipmentInput& in) const;
    double rateCommissionByAge(const AmerFleetShipmentInput& in) const;
    double rateCommission(const AmerFleetShipmentInput& in) const;
    std::vector<std::string> validate(const AmerFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
