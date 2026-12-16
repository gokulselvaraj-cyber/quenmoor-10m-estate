// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit allocation inputs as supplied by the quoting front ends.
struct EmeaTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string broker_ref{};
    std::string status_code{};
    double deductible_amount{};
    std::string currency_code{};
    bool approved_flag{};
    std::string remarks{};
    std::string cargo_class{};
    std::string vessel_name{};
};

/// EmeaTransitAllocationRater re-rates emea transit allocation when the vessel changes flag.
class EmeaTransitAllocationRater {
public:
    explicit EmeaTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitAllocationInput& in) const;
    double rateExcessForPeril(const EmeaTransitAllocationInput& in) const;
    double rateCommissionByRoute(const EmeaTransitAllocationInput& in) const;
    double rateExcess(const EmeaTransitAllocationInput& in) const;
    double rateSurcharge(const EmeaTransitAllocationInput& in) const;
    double rateExcessByRoute(const EmeaTransitAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
