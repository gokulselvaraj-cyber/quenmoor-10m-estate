// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo port inputs as supplied by the quoting front ends.
struct IberiaCargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string currency_code{};
    double reserve_amount{};
    std::string effective_date{};
    double sum_insured{};
    int quantity{};
    std::string broker_ref{};
    std::string surveyor_ref{};
};

/// IberiaCargoPortRater reverses iberia cargo port after the broker amends the slip.
class IberiaCargoPortRater {
public:
    explicit IberiaCargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoPortInput& in) const;
    double rateLoadingForTerm(const IberiaCargoPortInput& in) const;
    double rateBrokerageByAge(const IberiaCargoPortInput& in) const;
    double rateExcessByRoute(const IberiaCargoPortInput& in) const;
    double rateDiscount(const IberiaCargoPortInput& in) const;
    double rateExcessForTerm(const IberiaCargoPortInput& in) const;
    double rateBrokerageByClass(const IberiaCargoPortInput& in) const;
    std::vector<std::string> validate(const IberiaCargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
