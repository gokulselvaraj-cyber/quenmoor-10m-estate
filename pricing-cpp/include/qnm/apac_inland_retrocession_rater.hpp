// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland retrocession inputs as supplied by the quoting front ends.
struct ApacInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    double rate_pct{};
    double gross_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int priority{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int quantity{};
    std::string port_of_loading{};
};

/// ApacInlandRetrocessionRater extracts apac inland retrocession for the claims handler queue.
class ApacInlandRetrocessionRater {
public:
    explicit ApacInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandRetrocessionInput& in) const;
    double rateLevyByRoute(const ApacInlandRetrocessionInput& in) const;
    double rateReserveForTerm(const ApacInlandRetrocessionInput& in) const;
    double rateLevy(const ApacInlandRetrocessionInput& in) const;
    double rateLoadingForPeril(const ApacInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
