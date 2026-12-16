// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore shipment inputs as supplied by the quoting front ends.
struct IberiaOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    int priority{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string broker_ref{};
};

/// IberiaOffshoreShipmentRater reconciles iberia offshore shipment for the quarter-end accrual.
class IberiaOffshoreShipmentRater {
public:
    explicit IberiaOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreShipmentInput& in) const;
    double rateSurcharge(const IberiaOffshoreShipmentInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreShipmentInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreShipmentInput& in) const;
    double rateLevyByClass(const IberiaOffshoreShipmentInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreShipmentInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreShipmentInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreShipmentInput& in) const;
    double rateLevy(const IberiaOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
