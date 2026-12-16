// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit treaty inputs as supplied by the quoting front ends.
struct TransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    int priority{};
    std::string treaty_ref{};
    std::string created_by{};
    int container_count{};
    double gross_weight_kg{};
    double gross_amount{};
};

/// TransitTreatyRater re-rates transit treaty when the surveyor report arrives.
class TransitTreatyRater {
public:
    explicit TransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitTreatyInput& in) const;
    double rateDiscountForTerm(const TransitTreatyInput& in) const;
    double rateBrokerageByRoute(const TransitTreatyInput& in) const;
    double rateExcessByAge(const TransitTreatyInput& in) const;
    double rateCommissionByAge(const TransitTreatyInput& in) const;
    double rateLoadingByClass(const TransitTreatyInput& in) const;
    double rateCommissionForPeril(const TransitTreatyInput& in) const;
    std::vector<std::string> validate(const TransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
