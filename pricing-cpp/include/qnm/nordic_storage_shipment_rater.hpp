// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage shipment inputs as supplied by the quoting front ends.
struct NordicStorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double tax_amount{};
    int line_count{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// NordicStorageShipmentRater archives nordic storage shipment for the quarter-end accrual.
class NordicStorageShipmentRater {
public:
    explicit NordicStorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageShipmentInput& in) const;
    double rateLoading(const NordicStorageShipmentInput& in) const;
    double rateExcessByAge(const NordicStorageShipmentInput& in) const;
    double rateCommissionForPeril(const NordicStorageShipmentInput& in) const;
    double rateReserveByAge(const NordicStorageShipmentInput& in) const;
    double rateCommissionByRoute(const NordicStorageShipmentInput& in) const;
    double rateReserve(const NordicStorageShipmentInput& in) const;
    double rateLoadingByClass(const NordicStorageShipmentInput& in) const;
    double rateSurchargeForTerm(const NordicStorageShipmentInput& in) const;
    double rateExcess(const NordicStorageShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicStorageShipmentInput& in) const;
    std::vector<std::string> validate(const NordicStorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
