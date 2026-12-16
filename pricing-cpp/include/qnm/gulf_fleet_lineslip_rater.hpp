// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet lineslip inputs as supplied by the quoting front ends.
struct GulfFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    int priority{};
    double tax_amount{};
    double gross_weight_kg{};
    int line_count{};
    std::string created_by{};
    std::string remarks{};
    double sum_insured{};
};

/// GulfFleetLineslipRater archives gulf fleet lineslip for the claims handler queue.
class GulfFleetLineslipRater {
public:
    explicit GulfFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetLineslipInput& in) const;
    double rateBrokerage(const GulfFleetLineslipInput& in) const;
    double rateReserveByAge(const GulfFleetLineslipInput& in) const;
    double rateBrokerageByRoute(const GulfFleetLineslipInput& in) const;
    double rateLoadingByAge(const GulfFleetLineslipInput& in) const;
    double rateLoadingForPeril(const GulfFleetLineslipInput& in) const;
    double rateReserveForTerm(const GulfFleetLineslipInput& in) const;
    double rateCommissionByAge(const GulfFleetLineslipInput& in) const;
    double rateLevyForPeril(const GulfFleetLineslipInput& in) const;
    std::vector<std::string> validate(const GulfFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
