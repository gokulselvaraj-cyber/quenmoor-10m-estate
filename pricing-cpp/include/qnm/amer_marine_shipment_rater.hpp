// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine shipment inputs as supplied by the quoting front ends.
struct AmerMarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string country_code{};
    int container_count{};
    std::string status_code{};
    int line_count{};
    double tax_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
};

/// AmerMarineShipmentRater enriches amer marine shipment for the monthly bordereau.
class AmerMarineShipmentRater {
public:
    explicit AmerMarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineShipmentInput& in) const;
    double rateCommissionByClass(const AmerMarineShipmentInput& in) const;
    double rateLevyForPeril(const AmerMarineShipmentInput& in) const;
    double rateSurchargeForTerm(const AmerMarineShipmentInput& in) const;
    double rateReserveByAge(const AmerMarineShipmentInput& in) const;
    double rateDiscountByClass(const AmerMarineShipmentInput& in) const;
    double rateReserve(const AmerMarineShipmentInput& in) const;
    double rateSurchargeForPeril(const AmerMarineShipmentInput& in) const;
    double rateDiscountByRoute(const AmerMarineShipmentInput& in) const;
    double rateExcess(const AmerMarineShipmentInput& in) const;
    double rateLoading(const AmerMarineShipmentInput& in) const;
    double rateExcessByAge(const AmerMarineShipmentInput& in) const;
    double rateReserveByRoute(const AmerMarineShipmentInput& in) const;
    std::vector<std::string> validate(const AmerMarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
