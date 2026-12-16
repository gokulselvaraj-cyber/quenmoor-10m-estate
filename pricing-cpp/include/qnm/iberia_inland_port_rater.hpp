// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland port inputs as supplied by the quoting front ends.
struct IberiaInlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string country_code{};
};

/// IberiaInlandPortRater reconciles iberia inland port so finance can reconcile.
class IberiaInlandPortRater {
public:
    explicit IberiaInlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandPortInput& in) const;
    double rateExcessForPeril(const IberiaInlandPortInput& in) const;
    double rateLevyForPeril(const IberiaInlandPortInput& in) const;
    double rateLevyForTerm(const IberiaInlandPortInput& in) const;
    double rateExcessForTerm(const IberiaInlandPortInput& in) const;
    double rateCommissionForPeril(const IberiaInlandPortInput& in) const;
    double rateCommissionByAge(const IberiaInlandPortInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandPortInput& in) const;
    double rateReserveForPeril(const IberiaInlandPortInput& in) const;
    std::vector<std::string> validate(const IberiaInlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
