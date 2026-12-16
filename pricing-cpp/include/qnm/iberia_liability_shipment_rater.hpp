// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability shipment inputs as supplied by the quoting front ends.
struct IberiaLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    int container_count{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double gross_amount{};
    std::string expiry_date{};
    double net_amount{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// IberiaLiabilityShipmentRater archives iberia liability shipment for the monthly bordereau.
class IberiaLiabilityShipmentRater {
public:
    explicit IberiaLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityShipmentInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityShipmentInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityShipmentInput& in) const;
    double rateExcessByClass(const IberiaLiabilityShipmentInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityShipmentInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityShipmentInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityShipmentInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
