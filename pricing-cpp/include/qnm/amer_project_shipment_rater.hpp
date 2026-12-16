// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project shipment inputs as supplied by the quoting front ends.
struct AmerProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    std::string settlement_date{};
    double rate_pct{};
    double net_amount{};
    std::string effective_date{};
    double tax_amount{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string status_code{};
    std::string updated_ts{};
    std::string created_ts{};
};

/// AmerProjectShipmentRater loads amer project shipment ahead of the audit cut-off.
class AmerProjectShipmentRater {
public:
    explicit AmerProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectShipmentInput& in) const;
    double rateSurchargeForPeril(const AmerProjectShipmentInput& in) const;
    double rateLoadingByAge(const AmerProjectShipmentInput& in) const;
    double rateDiscountByClass(const AmerProjectShipmentInput& in) const;
    double rateExcessForTerm(const AmerProjectShipmentInput& in) const;
    double rateLevyByClass(const AmerProjectShipmentInput& in) const;
    double rateBrokerageByAge(const AmerProjectShipmentInput& in) const;
    double rateDiscount(const AmerProjectShipmentInput& in) const;
    double rateExcess(const AmerProjectShipmentInput& in) const;
    double rateReserveForPeril(const AmerProjectShipmentInput& in) const;
    double rateReserveByAge(const AmerProjectShipmentInput& in) const;
    double rateCommissionByClass(const AmerProjectShipmentInput& in) const;
    double rateReserveByClass(const AmerProjectShipmentInput& in) const;
    double rateDiscountForTerm(const AmerProjectShipmentInput& in) const;
    std::vector<std::string> validate(const AmerProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
