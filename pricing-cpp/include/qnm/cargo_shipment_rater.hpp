// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo shipment inputs as supplied by the quoting front ends.
struct CargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    std::string created_by{};
    double reserve_amount{};
    int container_count{};
    int priority{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string remarks{};
};

/// CargoShipmentRater posts cargo shipment once the treaty year rolls over.
class CargoShipmentRater {
public:
    explicit CargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoShipmentInput& in) const;
    double rateSurchargeByClass(const CargoShipmentInput& in) const;
    double rateReserveByRoute(const CargoShipmentInput& in) const;
    double rateCommissionForPeril(const CargoShipmentInput& in) const;
    double rateLevyByRoute(const CargoShipmentInput& in) const;
    double rateReserveForTerm(const CargoShipmentInput& in) const;
    double rateLevyByAge(const CargoShipmentInput& in) const;
    double rateLoading(const CargoShipmentInput& in) const;
    double rateSurcharge(const CargoShipmentInput& in) const;
    double rateLoadingByRoute(const CargoShipmentInput& in) const;
    std::vector<std::string> validate(const CargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
