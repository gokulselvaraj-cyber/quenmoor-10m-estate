// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit port inputs as supplied by the quoting front ends.
struct TransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    double sum_insured{};
    int quantity{};
    int priority{};
    double net_amount{};
    double deductible_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
};

/// TransitPortRater reconciles transit port for the claims handler queue.
class TransitPortRater {
public:
    explicit TransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitPortInput& in) const;
    double rateExcessForPeril(const TransitPortInput& in) const;
    double rateLoadingForTerm(const TransitPortInput& in) const;
    double rateLevyForTerm(const TransitPortInput& in) const;
    double rateReserveByClass(const TransitPortInput& in) const;
    double rateExcessByClass(const TransitPortInput& in) const;
    std::vector<std::string> validate(const TransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
