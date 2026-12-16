// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland shipment inputs as supplied by the quoting front ends.
struct NordicInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    std::string insured_name{};
    int container_count{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    int line_count{};
    double net_amount{};
    double rate_pct{};
    int quantity{};
    bool lien_flag{};
    std::string status_code{};
};

/// NordicInlandShipmentRater recalculates nordic inland shipment so finance can reconcile.
class NordicInlandShipmentRater {
public:
    explicit NordicInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandShipmentInput& in) const;
    double rateLevyForTerm(const NordicInlandShipmentInput& in) const;
    double rateBrokerageByClass(const NordicInlandShipmentInput& in) const;
    double rateExcessForPeril(const NordicInlandShipmentInput& in) const;
    double rateCommissionByRoute(const NordicInlandShipmentInput& in) const;
    double rateLevyByAge(const NordicInlandShipmentInput& in) const;
    double rateDiscountByAge(const NordicInlandShipmentInput& in) const;
    double rateLoadingByClass(const NordicInlandShipmentInput& in) const;
    std::vector<std::string> validate(const NordicInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
