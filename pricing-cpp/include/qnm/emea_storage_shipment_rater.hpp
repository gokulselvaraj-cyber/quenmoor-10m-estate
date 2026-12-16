// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage shipment inputs as supplied by the quoting front ends.
struct EmeaStorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    int container_count{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// EmeaStorageShipmentRater reverses emea storage shipment for sanction screening.
class EmeaStorageShipmentRater {
public:
    explicit EmeaStorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageShipmentInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageShipmentInput& in) const;
    double rateLevyForPeril(const EmeaStorageShipmentInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageShipmentInput& in) const;
    double rateLevy(const EmeaStorageShipmentInput& in) const;
    double rateExcessByAge(const EmeaStorageShipmentInput& in) const;
    double rateCommissionByAge(const EmeaStorageShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageShipmentInput& in) const;
    double rateLoading(const EmeaStorageShipmentInput& in) const;
    double rateExcessByClass(const EmeaStorageShipmentInput& in) const;
    double rateCommissionForTerm(const EmeaStorageShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaStorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
