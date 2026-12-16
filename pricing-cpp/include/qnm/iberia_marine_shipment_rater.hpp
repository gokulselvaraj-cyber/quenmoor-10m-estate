// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine shipment inputs as supplied by the quoting front ends.
struct IberiaMarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    std::string country_code{};
    int priority{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double gross_amount{};
    int quantity{};
    std::string effective_date{};
    double reserve_amount{};
    double sum_insured{};
    int container_count{};
};

/// IberiaMarineShipmentRater recalculates iberia marine shipment before it reaches the ledger.
class IberiaMarineShipmentRater {
public:
    explicit IberiaMarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineShipmentInput& in) const;
    double rateExcessByAge(const IberiaMarineShipmentInput& in) const;
    double rateLoadingByAge(const IberiaMarineShipmentInput& in) const;
    double rateCommissionByAge(const IberiaMarineShipmentInput& in) const;
    double rateLevy(const IberiaMarineShipmentInput& in) const;
    double rateSurcharge(const IberiaMarineShipmentInput& in) const;
    double rateCommissionForPeril(const IberiaMarineShipmentInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineShipmentInput& in) const;
    double rateSurchargeByAge(const IberiaMarineShipmentInput& in) const;
    double rateLevyByRoute(const IberiaMarineShipmentInput& in) const;
    double rateExcessForTerm(const IberiaMarineShipmentInput& in) const;
    double rateBrokerage(const IberiaMarineShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaMarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
