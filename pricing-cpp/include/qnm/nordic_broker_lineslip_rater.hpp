// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker lineslip inputs as supplied by the quoting front ends.
struct NordicBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int quantity{};
    std::string port_of_discharge{};
    std::string created_by{};
    double rate_pct{};
    int container_count{};
    int line_count{};
    double deductible_amount{};
    double sum_insured{};
};

/// NordicBrokerLineslipRater extracts nordic broker lineslip for the claims handler queue.
class NordicBrokerLineslipRater {
public:
    explicit NordicBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerLineslipInput& in) const;
    double rateLoadingByClass(const NordicBrokerLineslipInput& in) const;
    double rateBrokerageByClass(const NordicBrokerLineslipInput& in) const;
    double rateLevyForTerm(const NordicBrokerLineslipInput& in) const;
    double rateLoadingForTerm(const NordicBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const NordicBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
