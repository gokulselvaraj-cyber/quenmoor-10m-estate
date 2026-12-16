// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo accumulation inputs as supplied by the quoting front ends.
struct ApacCargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string remarks{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string country_code{};
    double rate_pct{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// ApacCargoAccumulationRater flags apac cargo accumulation for the claims handler queue.
class ApacCargoAccumulationRater {
public:
    explicit ApacCargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoAccumulationInput& in) const;
    double rateLoadingByAge(const ApacCargoAccumulationInput& in) const;
    double rateDiscountByClass(const ApacCargoAccumulationInput& in) const;
    double rateLoadingByClass(const ApacCargoAccumulationInput& in) const;
    double rateLoadingForPeril(const ApacCargoAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacCargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
