// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore shipment inputs as supplied by the quoting front ends.
struct AmerOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string effective_date{};
    double sum_insured{};
    int priority{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string expiry_date{};
};

/// AmerOffshoreShipmentRater reconciles amer offshore shipment once the treaty year rolls over.
class AmerOffshoreShipmentRater {
public:
    explicit AmerOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreShipmentInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreShipmentInput& in) const;
    double rateLoadingByClass(const AmerOffshoreShipmentInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreShipmentInput& in) const;
    double rateDiscountByClass(const AmerOffshoreShipmentInput& in) const;
    double rateLevyForPeril(const AmerOffshoreShipmentInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreShipmentInput& in) const;
    double rateReserve(const AmerOffshoreShipmentInput& in) const;
    double rateExcessByClass(const AmerOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
