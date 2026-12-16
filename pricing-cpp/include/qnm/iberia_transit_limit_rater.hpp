// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit limit inputs as supplied by the quoting front ends.
struct IberiaTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string created_by{};
    int line_count{};
    std::string remarks{};
    double rate_pct{};
    std::string contact_email{};
    std::string vessel_name{};
    double net_amount{};
};

/// IberiaTransitLimitRater screens iberia transit limit after the broker amends the slip.
class IberiaTransitLimitRater {
public:
    explicit IberiaTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitLimitInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitLimitInput& in) const;
    double rateLoadingByAge(const IberiaTransitLimitInput& in) const;
    double rateDiscountForTerm(const IberiaTransitLimitInput& in) const;
    double rateLevyByAge(const IberiaTransitLimitInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitLimitInput& in) const;
    std::vector<std::string> validate(const IberiaTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
