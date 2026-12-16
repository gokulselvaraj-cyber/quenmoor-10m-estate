// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit shipment inputs as supplied by the quoting front ends.
struct NordicTransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string created_ts{};
    double rate_pct{};
    double deductible_amount{};
    std::string created_by{};
    std::string country_code{};
    std::string status_code{};
    std::string updated_ts{};
    double sum_insured{};
    double net_amount{};
};

/// NordicTransitShipmentRater loads nordic transit shipment after the broker amends the slip.
class NordicTransitShipmentRater {
public:
    explicit NordicTransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitShipmentInput& in) const;
    double rateSurchargeByAge(const NordicTransitShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicTransitShipmentInput& in) const;
    double rateLoadingForPeril(const NordicTransitShipmentInput& in) const;
    double rateLoadingForTerm(const NordicTransitShipmentInput& in) const;
    double rateBrokerage(const NordicTransitShipmentInput& in) const;
    double rateCommissionByAge(const NordicTransitShipmentInput& in) const;
    double rateDiscountByAge(const NordicTransitShipmentInput& in) const;
    double rateReserveByRoute(const NordicTransitShipmentInput& in) const;
    double rateReserveForTerm(const NordicTransitShipmentInput& in) const;
    double rateReserveByAge(const NordicTransitShipmentInput& in) const;
    std::vector<std::string> validate(const NordicTransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
