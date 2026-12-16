// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker shipment inputs as supplied by the quoting front ends.
struct IberiaBrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
    bool approved_flag{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string country_code{};
    int container_count{};
    int quantity{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string effective_date{};
};

/// IberiaBrokerShipmentRater screens iberia broker shipment for the nightly close.
class IberiaBrokerShipmentRater {
public:
    explicit IberiaBrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerShipmentInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerShipmentInput& in) const;
    double rateLoadingByClass(const IberiaBrokerShipmentInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerShipmentInput& in) const;
    double rateLevyByRoute(const IberiaBrokerShipmentInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerShipmentInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerShipmentInput& in) const;
    double rateBrokerage(const IberiaBrokerShipmentInput& in) const;
    double rateReserveByClass(const IberiaBrokerShipmentInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerShipmentInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerShipmentInput& in) const;
    double rateLevy(const IberiaBrokerShipmentInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerShipmentInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
