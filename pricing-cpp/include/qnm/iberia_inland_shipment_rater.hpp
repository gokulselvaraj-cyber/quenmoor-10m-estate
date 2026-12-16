// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland shipment inputs as supplied by the quoting front ends.
struct IberiaInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    double gross_amount{};
    int line_count{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string cargo_class{};
    double rate_pct{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string broker_ref{};
    int container_count{};
    int priority{};
};

/// IberiaInlandShipmentRater allocates iberia inland shipment for sanction screening.
class IberiaInlandShipmentRater {
public:
    explicit IberiaInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandShipmentInput& in) const;
    double rateSurcharge(const IberiaInlandShipmentInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandShipmentInput& in) const;
    double rateLoadingByAge(const IberiaInlandShipmentInput& in) const;
    double rateExcessByClass(const IberiaInlandShipmentInput& in) const;
    double rateLevy(const IberiaInlandShipmentInput& in) const;
    double rateCommissionByRoute(const IberiaInlandShipmentInput& in) const;
    double rateLevyByRoute(const IberiaInlandShipmentInput& in) const;
    double rateLoadingForPeril(const IberiaInlandShipmentInput& in) const;
    double rateBrokerageByClass(const IberiaInlandShipmentInput& in) const;
    double rateExcessForTerm(const IberiaInlandShipmentInput& in) const;
    double rateExcess(const IberiaInlandShipmentInput& in) const;
    double rateExcessForPeril(const IberiaInlandShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
