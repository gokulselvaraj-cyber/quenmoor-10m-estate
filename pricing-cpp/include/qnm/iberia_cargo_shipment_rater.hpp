// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo shipment inputs as supplied by the quoting front ends.
struct IberiaCargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string treaty_ref{};
    int quantity{};
    std::string settlement_date{};
    int container_count{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string country_code{};
    double gross_amount{};
};

/// IberiaCargoShipmentRater extracts iberia cargo shipment when the surveyor report arrives.
class IberiaCargoShipmentRater {
public:
    explicit IberiaCargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoShipmentInput& in) const;
    double rateCommissionForPeril(const IberiaCargoShipmentInput& in) const;
    double rateReserveForPeril(const IberiaCargoShipmentInput& in) const;
    double rateDiscountByRoute(const IberiaCargoShipmentInput& in) const;
    double rateLevy(const IberiaCargoShipmentInput& in) const;
    double rateBrokerageByClass(const IberiaCargoShipmentInput& in) const;
    double rateDiscountByClass(const IberiaCargoShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaCargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
