// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore lineslip inputs as supplied by the quoting front ends.
struct AmerOffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// AmerOffshoreLineslipRater reconciles amer offshore lineslip for the quarter-end accrual.
class AmerOffshoreLineslipRater {
public:
    explicit AmerOffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreLineslipInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreLineslipInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreLineslipInput& in) const;
    double rateReserveForTerm(const AmerOffshoreLineslipInput& in) const;
    double rateCommission(const AmerOffshoreLineslipInput& in) const;
    double rateReserveForPeril(const AmerOffshoreLineslipInput& in) const;
    double rateExcessForPeril(const AmerOffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
