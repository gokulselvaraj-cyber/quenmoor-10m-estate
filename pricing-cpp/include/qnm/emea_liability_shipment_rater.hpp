// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability shipment inputs as supplied by the quoting front ends.
struct EmeaLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// EmeaLiabilityShipmentRater extracts emea liability shipment for the claims handler queue.
class EmeaLiabilityShipmentRater {
public:
    explicit EmeaLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityShipmentInput& in) const;
    double rateSurcharge(const EmeaLiabilityShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityShipmentInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityShipmentInput& in) const;
    double rateReserveByAge(const EmeaLiabilityShipmentInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityShipmentInput& in) const;
    double rateLevy(const EmeaLiabilityShipmentInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityShipmentInput& in) const;
    double rateExcess(const EmeaLiabilityShipmentInput& in) const;
    double rateExcessByClass(const EmeaLiabilityShipmentInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
