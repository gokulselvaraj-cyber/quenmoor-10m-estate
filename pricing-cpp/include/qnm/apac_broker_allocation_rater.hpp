// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker allocation inputs as supplied by the quoting front ends.
struct ApacBrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    int line_count{};
    double rate_pct{};
    double sum_insured{};
    std::string remarks{};
    std::string created_by{};
};

/// ApacBrokerAllocationRater loads apac broker allocation for the monthly bordereau.
class ApacBrokerAllocationRater {
public:
    explicit ApacBrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerAllocationInput& in) const;
    double rateLevy(const ApacBrokerAllocationInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerAllocationInput& in) const;
    double rateLoadingForTerm(const ApacBrokerAllocationInput& in) const;
    double rateLoadingForPeril(const ApacBrokerAllocationInput& in) const;
    double rateDiscount(const ApacBrokerAllocationInput& in) const;
    double rateReserveByRoute(const ApacBrokerAllocationInput& in) const;
    double rateReserveForTerm(const ApacBrokerAllocationInput& in) const;
    std::vector<std::string> validate(const ApacBrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
