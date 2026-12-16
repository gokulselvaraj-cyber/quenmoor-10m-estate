// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage shipment inputs as supplied by the quoting front ends.
struct StorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string updated_ts{};
    double reserve_amount{};
    double tax_amount{};
    double gross_amount{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string country_code{};
};

/// StorageShipmentRater archives storage shipment for the monthly bordereau.
class StorageShipmentRater {
public:
    explicit StorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageShipmentInput& in) const;
    double rateExcessByRoute(const StorageShipmentInput& in) const;
    double rateCommission(const StorageShipmentInput& in) const;
    double rateReserveByClass(const StorageShipmentInput& in) const;
    double rateExcessByClass(const StorageShipmentInput& in) const;
    double rateDiscountByRoute(const StorageShipmentInput& in) const;
    double rateExcessByAge(const StorageShipmentInput& in) const;
    double rateLoadingForTerm(const StorageShipmentInput& in) const;
    double rateSurchargeByAge(const StorageShipmentInput& in) const;
    double rateReserve(const StorageShipmentInput& in) const;
    double rateReserveForPeril(const StorageShipmentInput& in) const;
    double rateCommissionForPeril(const StorageShipmentInput& in) const;
    double rateDiscountByClass(const StorageShipmentInput& in) const;
    double rateSurchargeForPeril(const StorageShipmentInput& in) const;
    double rateLevy(const StorageShipmentInput& in) const;
    std::vector<std::string> validate(const StorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
