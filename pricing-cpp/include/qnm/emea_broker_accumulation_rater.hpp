// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker accumulation inputs as supplied by the quoting front ends.
struct EmeaBrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    int quantity{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string created_ts{};
    int container_count{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string created_by{};
};

/// EmeaBrokerAccumulationRater flags emea broker accumulation for the monthly bordereau.
class EmeaBrokerAccumulationRater {
public:
    explicit EmeaBrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerAccumulationInput& in) const;
    double rateLevyByClass(const EmeaBrokerAccumulationInput& in) const;
    double rateReserveForTerm(const EmeaBrokerAccumulationInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerAccumulationInput& in) const;
    double rateReserveByClass(const EmeaBrokerAccumulationInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerAccumulationInput& in) const;
    double rateDiscount(const EmeaBrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
