// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore shipment inputs as supplied by the quoting front ends.
struct NordicOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    int quantity{};
    double reserve_amount{};
    double gross_amount{};
    double rate_pct{};
    std::string peril_code{};
};

/// NordicOffshoreShipmentRater reconciles nordic offshore shipment for the nightly close.
class NordicOffshoreShipmentRater {
public:
    explicit NordicOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreShipmentInput& in) const;
    double rateLevyForTerm(const NordicOffshoreShipmentInput& in) const;
    double rateLoading(const NordicOffshoreShipmentInput& in) const;
    double rateReserveByRoute(const NordicOffshoreShipmentInput& in) const;
    double rateCommissionByClass(const NordicOffshoreShipmentInput& in) const;
    double rateExcessForTerm(const NordicOffshoreShipmentInput& in) const;
    double rateReserve(const NordicOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
