// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability shipment inputs as supplied by the quoting front ends.
struct LiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    int quantity{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double rate_pct{};
    double gross_amount{};
    bool lien_flag{};
};

/// LiabilityShipmentRater archives liability shipment ahead of the audit cut-off.
class LiabilityShipmentRater {
public:
    explicit LiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityShipmentInput& in) const;
    double rateDiscount(const LiabilityShipmentInput& in) const;
    double rateExcessByRoute(const LiabilityShipmentInput& in) const;
    double rateDiscountByRoute(const LiabilityShipmentInput& in) const;
    double rateSurchargeByRoute(const LiabilityShipmentInput& in) const;
    double rateReserveForPeril(const LiabilityShipmentInput& in) const;
    double rateExcess(const LiabilityShipmentInput& in) const;
    double rateReserveForTerm(const LiabilityShipmentInput& in) const;
    double rateDiscountForTerm(const LiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const LiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
