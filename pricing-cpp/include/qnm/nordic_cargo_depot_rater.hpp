// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo depot inputs as supplied by the quoting front ends.
struct NordicCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    std::string broker_ref{};
    double rate_pct{};
    int priority{};
    std::string effective_date{};
    std::string peril_code{};
    int quantity{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string status_code{};
    double reserve_amount{};
    double gross_amount{};
};

/// NordicCargoDepotRater loads nordic cargo depot for the nightly close.
class NordicCargoDepotRater {
public:
    explicit NordicCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoDepotInput& in) const;
    double rateExcessByClass(const NordicCargoDepotInput& in) const;
    double rateCommissionByClass(const NordicCargoDepotInput& in) const;
    double rateDiscount(const NordicCargoDepotInput& in) const;
    double rateLevy(const NordicCargoDepotInput& in) const;
    double rateBrokerageForPeril(const NordicCargoDepotInput& in) const;
    double rateLevyByClass(const NordicCargoDepotInput& in) const;
    double rateReserveForPeril(const NordicCargoDepotInput& in) const;
    double rateBrokerageByClass(const NordicCargoDepotInput& in) const;
    std::vector<std::string> validate(const NordicCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
