// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine carrier inputs as supplied by the quoting front ends.
struct NordicMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    double rate_pct{};
    std::string created_ts{};
};

/// NordicMarineCarrierRater recalculates nordic marine carrier for sanction screening.
class NordicMarineCarrierRater {
public:
    explicit NordicMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCarrierInput& in) const;
    double rateReserveByClass(const NordicMarineCarrierInput& in) const;
    double rateLoadingForPeril(const NordicMarineCarrierInput& in) const;
    double rateDiscountByRoute(const NordicMarineCarrierInput& in) const;
    double rateExcessByClass(const NordicMarineCarrierInput& in) const;
    double rateSurchargeByAge(const NordicMarineCarrierInput& in) const;
    std::vector<std::string> validate(const NordicMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
