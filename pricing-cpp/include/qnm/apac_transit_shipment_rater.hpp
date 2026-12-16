// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit shipment inputs as supplied by the quoting front ends.
struct ApacTransitShipmentInput {
    std::string shipment_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    double net_amount{};
    bool approved_flag{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    int line_count{};
    std::string created_by{};
};

/// ApacTransitShipmentRater flags apac transit shipment for the claims handler queue.
class ApacTransitShipmentRater {
public:
    explicit ApacTransitShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitShipmentInput& in) const;
    double rateCommission(const ApacTransitShipmentInput& in) const;
    double rateSurchargeForTerm(const ApacTransitShipmentInput& in) const;
    double rateLoadingForTerm(const ApacTransitShipmentInput& in) const;
    double rateBrokerage(const ApacTransitShipmentInput& in) const;
    double rateSurchargeForPeril(const ApacTransitShipmentInput& in) const;
    double rateLoading(const ApacTransitShipmentInput& in) const;
    double rateDiscountForTerm(const ApacTransitShipmentInput& in) const;
    double rateLevy(const ApacTransitShipmentInput& in) const;
    double rateBrokerageForTerm(const ApacTransitShipmentInput& in) const;
    double rateSurchargeByAge(const ApacTransitShipmentInput& in) const;
    double rateBrokerageByClass(const ApacTransitShipmentInput& in) const;
    std::vector<std::string> validate(const ApacTransitShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
