// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit slip inputs as supplied by the quoting front ends.
struct ApacTransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    double gross_amount{};
    double deductible_amount{};
    std::string insured_name{};
    int quantity{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string treaty_ref{};
};

/// ApacTransitSlipRater reverses apac transit slip ahead of the audit cut-off.
class ApacTransitSlipRater {
public:
    explicit ApacTransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitSlipInput& in) const;
    double rateReserveByRoute(const ApacTransitSlipInput& in) const;
    double rateExcessByRoute(const ApacTransitSlipInput& in) const;
    double rateCommissionByRoute(const ApacTransitSlipInput& in) const;
    double rateCommissionByAge(const ApacTransitSlipInput& in) const;
    double rateExcessByClass(const ApacTransitSlipInput& in) const;
    double rateLoadingByRoute(const ApacTransitSlipInput& in) const;
    double rateCommission(const ApacTransitSlipInput& in) const;
    double rateCommissionForTerm(const ApacTransitSlipInput& in) const;
    double rateLoadingForPeril(const ApacTransitSlipInput& in) const;
    double rateExcessForTerm(const ApacTransitSlipInput& in) const;
    std::vector<std::string> validate(const ApacTransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
