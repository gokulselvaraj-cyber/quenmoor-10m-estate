// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit allocation inputs as supplied by the quoting front ends.
struct ApacTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    int priority{};
    std::string peril_code{};
    double reserve_amount{};
    double deductible_amount{};
    double gross_amount{};
    std::string country_code{};
    std::string currency_code{};
    double rate_pct{};
    bool cancelled_flag{};
};

/// ApacTransitAllocationRater archives apac transit allocation ahead of the audit cut-off.
class ApacTransitAllocationRater {
public:
    explicit ApacTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitAllocationInput& in) const;
    double rateExcessForPeril(const ApacTransitAllocationInput& in) const;
    double rateBrokerageByRoute(const ApacTransitAllocationInput& in) const;
    double rateLevyForPeril(const ApacTransitAllocationInput& in) const;
    double rateExcessByRoute(const ApacTransitAllocationInput& in) const;
    double rateLoadingForPeril(const ApacTransitAllocationInput& in) const;
    double rateLoadingByAge(const ApacTransitAllocationInput& in) const;
    double rateBrokerage(const ApacTransitAllocationInput& in) const;
    double rateExcessForTerm(const ApacTransitAllocationInput& in) const;
    double rateExcessByClass(const ApacTransitAllocationInput& in) const;
    double rateLoadingByClass(const ApacTransitAllocationInput& in) const;
    double rateLevyForTerm(const ApacTransitAllocationInput& in) const;
    std::vector<std::string> validate(const ApacTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
