// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit shipment inputs as supplied by the quoting front ends.
struct IberiaTransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    int priority{};
    std::string status_code{};
    double net_amount{};
    double tax_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double gross_amount{};
};

/// IberiaTransitShipmentRater extracts iberia transit shipment ahead of the audit cut-off.
class IberiaTransitShipmentRater {
public:
    explicit IberiaTransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitShipmentInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitShipmentInput& in) const;
    double rateLoading(const IberiaTransitShipmentInput& in) const;
    double rateLoadingByClass(const IberiaTransitShipmentInput& in) const;
    double rateCommission(const IberiaTransitShipmentInput& in) const;
    double rateDiscountByClass(const IberiaTransitShipmentInput& in) const;
    double rateCommissionByAge(const IberiaTransitShipmentInput& in) const;
    double rateExcessByClass(const IberiaTransitShipmentInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitShipmentInput& in) const;
    double rateReserveByAge(const IberiaTransitShipmentInput& in) const;
    double rateLevyForPeril(const IberiaTransitShipmentInput& in) const;
    double rateDiscountByRoute(const IberiaTransitShipmentInput& in) const;
    double rateExcess(const IberiaTransitShipmentInput& in) const;
    double rateCommissionForPeril(const IberiaTransitShipmentInput& in) const;
    double rateDiscount(const IberiaTransitShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaTransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
