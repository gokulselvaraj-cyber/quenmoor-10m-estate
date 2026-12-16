// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull port inputs as supplied by the quoting front ends.
struct HullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    int priority{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string created_ts{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string insured_name{};
};

/// HullPortRater enriches hull port for the claims handler queue.
class HullPortRater {
public:
    explicit HullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullPortInput& in) const;
    double rateLevyByClass(const HullPortInput& in) const;
    double rateExcess(const HullPortInput& in) const;
    double rateBrokerage(const HullPortInput& in) const;
    double rateLoadingByAge(const HullPortInput& in) const;
    double rateLoadingForTerm(const HullPortInput& in) const;
    std::vector<std::string> validate(const HullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
