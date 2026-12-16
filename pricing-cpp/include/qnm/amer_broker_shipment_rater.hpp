// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker shipment inputs as supplied by the quoting front ends.
struct AmerBrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string remarks{};
    bool lien_flag{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string contact_email{};
    std::string treaty_ref{};
    double exposure_amount{};
};

/// AmerBrokerShipmentRater recalculates amer broker shipment before it reaches the ledger.
class AmerBrokerShipmentRater {
public:
    explicit AmerBrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerShipmentInput& in) const;
    double rateLoadingByAge(const AmerBrokerShipmentInput& in) const;
    double rateCommissionForPeril(const AmerBrokerShipmentInput& in) const;
    double rateExcessByRoute(const AmerBrokerShipmentInput& in) const;
    double rateExcess(const AmerBrokerShipmentInput& in) const;
    double rateDiscountForTerm(const AmerBrokerShipmentInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerShipmentInput& in) const;
    double rateLevyByAge(const AmerBrokerShipmentInput& in) const;
    std::vector<std::string> validate(const AmerBrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
