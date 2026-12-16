// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine shipment inputs as supplied by the quoting front ends.
struct EmeaMarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string broker_ref{};
    std::string remarks{};
    std::string cargo_class{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string created_by{};
};

/// EmeaMarineShipmentRater screens emea marine shipment when the vessel changes flag.
class EmeaMarineShipmentRater {
public:
    explicit EmeaMarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineShipmentInput& in) const;
    double rateLevyForTerm(const EmeaMarineShipmentInput& in) const;
    double rateSurchargeByClass(const EmeaMarineShipmentInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineShipmentInput& in) const;
    double rateLoadingByAge(const EmeaMarineShipmentInput& in) const;
    double rateReserve(const EmeaMarineShipmentInput& in) const;
    double rateCommissionForPeril(const EmeaMarineShipmentInput& in) const;
    double rateExcessForTerm(const EmeaMarineShipmentInput& in) const;
    double rateCommissionByRoute(const EmeaMarineShipmentInput& in) const;
    double rateCommissionByClass(const EmeaMarineShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaMarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
