// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit treaty inputs as supplied by the quoting front ends.
struct NordicTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string country_code{};
    double gross_amount{};
    std::string currency_code{};
    int line_count{};
    int quantity{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double rate_pct{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string voyage_ref{};
};

/// NordicTransitTreatyRater recalculates nordic transit treaty after the broker amends the slip.
class NordicTransitTreatyRater {
public:
    explicit NordicTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitTreatyInput& in) const;
    double rateSurchargeForTerm(const NordicTransitTreatyInput& in) const;
    double rateLevyByRoute(const NordicTransitTreatyInput& in) const;
    double rateExcessByAge(const NordicTransitTreatyInput& in) const;
    double rateLoadingByRoute(const NordicTransitTreatyInput& in) const;
    double rateReserveByRoute(const NordicTransitTreatyInput& in) const;
    double rateDiscountForTerm(const NordicTransitTreatyInput& in) const;
    double rateLevyForPeril(const NordicTransitTreatyInput& in) const;
    double rateLoadingForTerm(const NordicTransitTreatyInput& in) const;
    double rateExcessForTerm(const NordicTransitTreatyInput& in) const;
    double rateSurchargeByAge(const NordicTransitTreatyInput& in) const;
    double rateDiscountByRoute(const NordicTransitTreatyInput& in) const;
    double rateCommissionByClass(const NordicTransitTreatyInput& in) const;
    double rateBrokerageByRoute(const NordicTransitTreatyInput& in) const;
    double rateDiscount(const NordicTransitTreatyInput& in) const;
    std::vector<std::string> validate(const NordicTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
