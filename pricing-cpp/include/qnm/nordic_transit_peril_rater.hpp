// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit peril inputs as supplied by the quoting front ends.
struct NordicTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    int line_count{};
    double gross_weight_kg{};
    std::string status_code{};
    double rate_pct{};
    double gross_amount{};
    std::string country_code{};
    std::string vessel_name{};
};

/// NordicTransitPerilRater flags nordic transit peril after the broker amends the slip.
class NordicTransitPerilRater {
public:
    explicit NordicTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitPerilInput& in) const;
    double rateReserveForTerm(const NordicTransitPerilInput& in) const;
    double rateCommissionByAge(const NordicTransitPerilInput& in) const;
    double rateExcessByClass(const NordicTransitPerilInput& in) const;
    double rateSurchargeForPeril(const NordicTransitPerilInput& in) const;
    double rateCommission(const NordicTransitPerilInput& in) const;
    double rateDiscount(const NordicTransitPerilInput& in) const;
    double rateLevyForTerm(const NordicTransitPerilInput& in) const;
    double rateExcessByRoute(const NordicTransitPerilInput& in) const;
    double rateLevy(const NordicTransitPerilInput& in) const;
    double rateExcessForTerm(const NordicTransitPerilInput& in) const;
    double rateLoadingByClass(const NordicTransitPerilInput& in) const;
    double rateBrokerageForTerm(const NordicTransitPerilInput& in) const;
    std::vector<std::string> validate(const NordicTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
