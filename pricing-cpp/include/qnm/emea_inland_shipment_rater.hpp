// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland shipment inputs as supplied by the quoting front ends.
struct EmeaInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string port_of_discharge{};
};

/// EmeaInlandShipmentRater flags emea inland shipment for the claims handler queue.
class EmeaInlandShipmentRater {
public:
    explicit EmeaInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandShipmentInput& in) const;
    double rateCommissionByClass(const EmeaInlandShipmentInput& in) const;
    double rateDiscountForTerm(const EmeaInlandShipmentInput& in) const;
    double rateExcessByAge(const EmeaInlandShipmentInput& in) const;
    double rateReserveByRoute(const EmeaInlandShipmentInput& in) const;
    double rateSurcharge(const EmeaInlandShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
