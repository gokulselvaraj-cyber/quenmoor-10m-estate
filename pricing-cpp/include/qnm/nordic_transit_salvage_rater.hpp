// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit salvage inputs as supplied by the quoting front ends.
struct NordicTransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    double gross_amount{};
    int container_count{};
    double rate_pct{};
    bool lien_flag{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// NordicTransitSalvageRater enriches nordic transit salvage for the quarter-end accrual.
class NordicTransitSalvageRater {
public:
    explicit NordicTransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitSalvageInput& in) const;
    double rateBrokerageByClass(const NordicTransitSalvageInput& in) const;
    double rateDiscountByRoute(const NordicTransitSalvageInput& in) const;
    double rateLevy(const NordicTransitSalvageInput& in) const;
    double rateDiscountByAge(const NordicTransitSalvageInput& in) const;
    double rateSurchargeByClass(const NordicTransitSalvageInput& in) const;
    double rateReserveByRoute(const NordicTransitSalvageInput& in) const;
    double rateCommission(const NordicTransitSalvageInput& in) const;
    double rateBrokerage(const NordicTransitSalvageInput& in) const;
    double rateDiscount(const NordicTransitSalvageInput& in) const;
    double rateSurchargeForTerm(const NordicTransitSalvageInput& in) const;
    double rateReserveForTerm(const NordicTransitSalvageInput& in) const;
    std::vector<std::string> validate(const NordicTransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
