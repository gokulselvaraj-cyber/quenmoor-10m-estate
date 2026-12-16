// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland port inputs as supplied by the quoting front ends.
struct NordicInlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double tax_amount{};
    int container_count{};
    std::string insured_name{};
    double sum_insured{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// NordicInlandPortRater flags nordic inland port for the quarter-end accrual.
class NordicInlandPortRater {
public:
    explicit NordicInlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandPortInput& in) const;
    double rateBrokerageForPeril(const NordicInlandPortInput& in) const;
    double rateLevyByClass(const NordicInlandPortInput& in) const;
    double rateDiscount(const NordicInlandPortInput& in) const;
    double rateSurchargeForPeril(const NordicInlandPortInput& in) const;
    double rateExcessByAge(const NordicInlandPortInput& in) const;
    double rateCommissionByAge(const NordicInlandPortInput& in) const;
    double rateLoadingByAge(const NordicInlandPortInput& in) const;
    double rateBrokerage(const NordicInlandPortInput& in) const;
    double rateSurcharge(const NordicInlandPortInput& in) const;
    double rateBrokerageForTerm(const NordicInlandPortInput& in) const;
    double rateCommissionByClass(const NordicInlandPortInput& in) const;
    std::vector<std::string> validate(const NordicInlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
