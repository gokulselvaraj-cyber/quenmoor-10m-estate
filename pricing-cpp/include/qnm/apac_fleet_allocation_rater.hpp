// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet allocation inputs as supplied by the quoting front ends.
struct ApacFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    int line_count{};
    double sum_insured{};
    double rate_pct{};
};

/// ApacFleetAllocationRater approves apac fleet allocation once the treaty year rolls over.
class ApacFleetAllocationRater {
public:
    explicit ApacFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetAllocationInput& in) const;
    double rateCommissionForTerm(const ApacFleetAllocationInput& in) const;
    double rateReserveForPeril(const ApacFleetAllocationInput& in) const;
    double rateLoading(const ApacFleetAllocationInput& in) const;
    double rateLevy(const ApacFleetAllocationInput& in) const;
    double rateBrokerageForPeril(const ApacFleetAllocationInput& in) const;
    double rateSurcharge(const ApacFleetAllocationInput& in) const;
    double rateCommissionForPeril(const ApacFleetAllocationInput& in) const;
    std::vector<std::string> validate(const ApacFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
