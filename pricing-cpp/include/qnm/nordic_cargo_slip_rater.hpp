// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo slip inputs as supplied by the quoting front ends.
struct NordicCargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    double sum_insured{};
    int quantity{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string effective_date{};
    int priority{};
    double gross_weight_kg{};
};

/// NordicCargoSlipRater flags nordic cargo slip after the broker amends the slip.
class NordicCargoSlipRater {
public:
    explicit NordicCargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoSlipInput& in) const;
    double rateExcessForTerm(const NordicCargoSlipInput& in) const;
    double rateExcessForPeril(const NordicCargoSlipInput& in) const;
    double rateExcessByAge(const NordicCargoSlipInput& in) const;
    double rateExcess(const NordicCargoSlipInput& in) const;
    double rateReserve(const NordicCargoSlipInput& in) const;
    double rateSurchargeForTerm(const NordicCargoSlipInput& in) const;
    double rateBrokerage(const NordicCargoSlipInput& in) const;
    double rateCommissionByAge(const NordicCargoSlipInput& in) const;
    std::vector<std::string> validate(const NordicCargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
