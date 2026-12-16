// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker accumulation inputs as supplied by the quoting front ends.
struct IberiaBrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    double net_amount{};
    std::string currency_code{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string status_code{};
    double sum_insured{};
};

/// IberiaBrokerAccumulationRater posts iberia broker accumulation when the surveyor report arrives.
class IberiaBrokerAccumulationRater {
public:
    explicit IberiaBrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerAccumulationInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerAccumulationInput& in) const;
    double rateLevyByAge(const IberiaBrokerAccumulationInput& in) const;
    double rateLevyByClass(const IberiaBrokerAccumulationInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
