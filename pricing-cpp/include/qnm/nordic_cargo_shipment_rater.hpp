// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo shipment inputs as supplied by the quoting front ends.
struct NordicCargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    std::string status_code{};
    std::string settlement_date{};
    std::string remarks{};
    std::string expiry_date{};
    std::string vessel_name{};
    int priority{};
    double tax_amount{};
    std::string surveyor_ref{};
    int container_count{};
    std::string country_code{};
};

/// NordicCargoShipmentRater screens nordic cargo shipment after the broker amends the slip.
class NordicCargoShipmentRater {
public:
    explicit NordicCargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoShipmentInput& in) const;
    double rateLoadingByAge(const NordicCargoShipmentInput& in) const;
    double rateCommission(const NordicCargoShipmentInput& in) const;
    double rateDiscount(const NordicCargoShipmentInput& in) const;
    double rateSurchargeByRoute(const NordicCargoShipmentInput& in) const;
    double rateExcessForTerm(const NordicCargoShipmentInput& in) const;
    double rateReserveByAge(const NordicCargoShipmentInput& in) const;
    double rateBrokerageForTerm(const NordicCargoShipmentInput& in) const;
    double rateLoadingByRoute(const NordicCargoShipmentInput& in) const;
    double rateReserveForTerm(const NordicCargoShipmentInput& in) const;
    std::vector<std::string> validate(const NordicCargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
