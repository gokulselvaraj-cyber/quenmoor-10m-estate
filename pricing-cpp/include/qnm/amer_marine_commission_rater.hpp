// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine commission inputs as supplied by the quoting front ends.
struct AmerMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    std::string currency_code{};
    int priority{};
    std::string insured_name{};
    std::string created_by{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double sum_insured{};
    int container_count{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// AmerMarineCommissionRater enriches amer marine commission when the surveyor report arrives.
class AmerMarineCommissionRater {
public:
    explicit AmerMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCommissionInput& in) const;
    double rateBrokerageByAge(const AmerMarineCommissionInput& in) const;
    double rateCommissionByAge(const AmerMarineCommissionInput& in) const;
    double rateExcessByClass(const AmerMarineCommissionInput& in) const;
    double rateLevy(const AmerMarineCommissionInput& in) const;
    std::vector<std::string> validate(const AmerMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
