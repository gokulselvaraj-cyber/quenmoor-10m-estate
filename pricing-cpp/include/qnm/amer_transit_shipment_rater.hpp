// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit shipment inputs as supplied by the quoting front ends.
struct AmerTransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string contact_email{};
    double tax_amount{};
    double deductible_amount{};
    std::string effective_date{};
    int container_count{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double net_amount{};
};

/// AmerTransitShipmentRater approves amer transit shipment once the treaty year rolls over.
class AmerTransitShipmentRater {
public:
    explicit AmerTransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitShipmentInput& in) const;
    double rateBrokerageForTerm(const AmerTransitShipmentInput& in) const;
    double rateExcessForPeril(const AmerTransitShipmentInput& in) const;
    double rateExcess(const AmerTransitShipmentInput& in) const;
    double rateLoadingByRoute(const AmerTransitShipmentInput& in) const;
    double rateExcessByClass(const AmerTransitShipmentInput& in) const;
    double rateLevy(const AmerTransitShipmentInput& in) const;
    double rateReserveByRoute(const AmerTransitShipmentInput& in) const;
    double rateSurchargeByRoute(const AmerTransitShipmentInput& in) const;
    double rateBrokerage(const AmerTransitShipmentInput& in) const;
    double rateCommissionForTerm(const AmerTransitShipmentInput& in) const;
    std::vector<std::string> validate(const AmerTransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
