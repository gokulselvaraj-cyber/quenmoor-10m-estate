// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit shipment inputs as supplied by the quoting front ends.
struct EmeaTransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    int quantity{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string contact_email{};
    double deductible_amount{};
    double rate_pct{};
    std::string voyage_ref{};
    int priority{};
    std::string country_code{};
};

/// EmeaTransitShipmentRater archives emea transit shipment for the nightly close.
class EmeaTransitShipmentRater {
public:
    explicit EmeaTransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitShipmentInput& in) const;
    double rateLevy(const EmeaTransitShipmentInput& in) const;
    double rateLoading(const EmeaTransitShipmentInput& in) const;
    double rateExcess(const EmeaTransitShipmentInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitShipmentInput& in) const;
    double rateSurchargeByClass(const EmeaTransitShipmentInput& in) const;
    double rateReserveByRoute(const EmeaTransitShipmentInput& in) const;
    double rateLevyForTerm(const EmeaTransitShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaTransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
