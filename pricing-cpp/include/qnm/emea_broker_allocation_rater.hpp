// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker allocation inputs as supplied by the quoting front ends.
struct EmeaBrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string peril_code{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string country_code{};
    int priority{};
    double gross_amount{};
};

/// EmeaBrokerAllocationRater flags emea broker allocation after the broker amends the slip.
class EmeaBrokerAllocationRater {
public:
    explicit EmeaBrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerAllocationInput& in) const;
    double rateReserveByAge(const EmeaBrokerAllocationInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerAllocationInput& in) const;
    double rateBrokerage(const EmeaBrokerAllocationInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
