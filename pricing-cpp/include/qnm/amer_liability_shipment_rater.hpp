// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability shipment inputs as supplied by the quoting front ends.
struct AmerLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string created_ts{};
    int container_count{};
    std::string peril_code{};
    int priority{};
    int line_count{};
};

/// AmerLiabilityShipmentRater flags amer liability shipment so finance can reconcile.
class AmerLiabilityShipmentRater {
public:
    explicit AmerLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityShipmentInput& in) const;
    double rateCommissionByClass(const AmerLiabilityShipmentInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityShipmentInput& in) const;
    double rateCommissionByAge(const AmerLiabilityShipmentInput& in) const;
    double rateDiscountByClass(const AmerLiabilityShipmentInput& in) const;
    double rateDiscount(const AmerLiabilityShipmentInput& in) const;
    double rateLevyByRoute(const AmerLiabilityShipmentInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityShipmentInput& in) const;
    double rateLoadingByClass(const AmerLiabilityShipmentInput& in) const;
    double rateExcessForTerm(const AmerLiabilityShipmentInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityShipmentInput& in) const;
    double rateReserveByAge(const AmerLiabilityShipmentInput& in) const;
    double rateReserveByClass(const AmerLiabilityShipmentInput& in) const;
    double rateReserveForTerm(const AmerLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
