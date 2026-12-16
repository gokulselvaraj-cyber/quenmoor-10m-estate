// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore shipment inputs as supplied by the quoting front ends.
struct EmeaOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string status_code{};
    std::string cargo_class{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string created_by{};
    std::string port_of_loading{};
};

/// EmeaOffshoreShipmentRater re-rates emea offshore shipment for the claims handler queue.
class EmeaOffshoreShipmentRater {
public:
    explicit EmeaOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreShipmentInput& in) const;
    double rateLevy(const EmeaOffshoreShipmentInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreShipmentInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreShipmentInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreShipmentInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreShipmentInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreShipmentInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
