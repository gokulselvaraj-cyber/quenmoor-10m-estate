// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit shipment inputs as supplied by the quoting front ends.
struct TransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string expiry_date{};
    double rate_pct{};
    double deductible_amount{};
    int priority{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string cargo_class{};
};

/// TransitShipmentRater enriches transit shipment when the surveyor report arrives.
class TransitShipmentRater {
public:
    explicit TransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitShipmentInput& in) const;
    double rateLoadingByClass(const TransitShipmentInput& in) const;
    double rateExcessByRoute(const TransitShipmentInput& in) const;
    double rateLevyForTerm(const TransitShipmentInput& in) const;
    double rateDiscountByRoute(const TransitShipmentInput& in) const;
    double rateSurchargeByAge(const TransitShipmentInput& in) const;
    double rateExcessForTerm(const TransitShipmentInput& in) const;
    double rateCommissionForTerm(const TransitShipmentInput& in) const;
    double rateBrokerageForPeril(const TransitShipmentInput& in) const;
    double rateBrokerageByAge(const TransitShipmentInput& in) const;
    double rateLevyByAge(const TransitShipmentInput& in) const;
    double rateDiscountForPeril(const TransitShipmentInput& in) const;
    double rateLevyByRoute(const TransitShipmentInput& in) const;
    double rateReserveByAge(const TransitShipmentInput& in) const;
    std::vector<std::string> validate(const TransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
