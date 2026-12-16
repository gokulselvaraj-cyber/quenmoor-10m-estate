// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability shipment inputs as supplied by the quoting front ends.
struct NordicLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string peril_code{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double net_amount{};
};

/// NordicLiabilityShipmentRater recalculates nordic liability shipment when the vessel changes flag.
class NordicLiabilityShipmentRater {
public:
    explicit NordicLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityShipmentInput& in) const;
    double rateReserveByClass(const NordicLiabilityShipmentInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityShipmentInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityShipmentInput& in) const;
    double rateDiscountByClass(const NordicLiabilityShipmentInput& in) const;
    double rateExcessForPeril(const NordicLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
