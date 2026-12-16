// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland cession inputs as supplied by the quoting front ends.
struct NordicInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    std::string status_code{};
    int priority{};
    std::string country_code{};
    double net_amount{};
    double rate_pct{};
    double tax_amount{};
    int container_count{};
    std::string broker_ref{};
    bool lien_flag{};
};

/// NordicInlandCessionRater posts nordic inland cession after the broker amends the slip.
class NordicInlandCessionRater {
public:
    explicit NordicInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCessionInput& in) const;
    double rateBrokerageByRoute(const NordicInlandCessionInput& in) const;
    double rateCommissionForTerm(const NordicInlandCessionInput& in) const;
    double rateExcessByRoute(const NordicInlandCessionInput& in) const;
    double rateLevyForPeril(const NordicInlandCessionInput& in) const;
    double rateLoading(const NordicInlandCessionInput& in) const;
    std::vector<std::string> validate(const NordicInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
