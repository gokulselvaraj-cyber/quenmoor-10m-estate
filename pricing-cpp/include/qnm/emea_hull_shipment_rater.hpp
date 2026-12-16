// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull shipment inputs as supplied by the quoting front ends.
struct EmeaHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    int line_count{};
    double gross_amount{};
    std::string currency_code{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string contact_email{};
    int container_count{};
};

/// EmeaHullShipmentRater recalculates emea hull shipment before it reaches the ledger.
class EmeaHullShipmentRater {
public:
    explicit EmeaHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullShipmentInput& in) const;
    double rateReserveByAge(const EmeaHullShipmentInput& in) const;
    double rateBrokerageForPeril(const EmeaHullShipmentInput& in) const;
    double rateExcessByClass(const EmeaHullShipmentInput& in) const;
    double rateCommissionByAge(const EmeaHullShipmentInput& in) const;
    double rateLevy(const EmeaHullShipmentInput& in) const;
    double rateSurchargeByAge(const EmeaHullShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
