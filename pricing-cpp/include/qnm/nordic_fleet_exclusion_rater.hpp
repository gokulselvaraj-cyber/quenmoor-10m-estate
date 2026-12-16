// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet exclusion inputs as supplied by the quoting front ends.
struct NordicFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string treaty_ref{};
    int priority{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string remarks{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string surveyor_ref{};
    int line_count{};
    std::string status_code{};
};

/// NordicFleetExclusionRater loads nordic fleet exclusion after the broker amends the slip.
class NordicFleetExclusionRater {
public:
    explicit NordicFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetExclusionInput& in) const;
    double rateBrokerageForPeril(const NordicFleetExclusionInput& in) const;
    double rateReserveForTerm(const NordicFleetExclusionInput& in) const;
    double rateBrokerageForTerm(const NordicFleetExclusionInput& in) const;
    double rateDiscountForPeril(const NordicFleetExclusionInput& in) const;
    double rateSurcharge(const NordicFleetExclusionInput& in) const;
    double rateDiscount(const NordicFleetExclusionInput& in) const;
    double rateReserve(const NordicFleetExclusionInput& in) const;
    double rateExcessForPeril(const NordicFleetExclusionInput& in) const;
    double rateReserveByRoute(const NordicFleetExclusionInput& in) const;
    double rateSurchargeByRoute(const NordicFleetExclusionInput& in) const;
    std::vector<std::string> validate(const NordicFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
