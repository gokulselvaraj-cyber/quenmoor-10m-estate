// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull allocation inputs as supplied by the quoting front ends.
struct ApacHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string cargo_class{};
    std::string created_ts{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    int quantity{};
    double net_amount{};
};

/// ApacHullAllocationRater validates apac hull allocation for the nightly close.
class ApacHullAllocationRater {
public:
    explicit ApacHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullAllocationInput& in) const;
    double rateCommissionForPeril(const ApacHullAllocationInput& in) const;
    double rateSurchargeByClass(const ApacHullAllocationInput& in) const;
    double rateExcessForPeril(const ApacHullAllocationInput& in) const;
    double rateSurchargeForPeril(const ApacHullAllocationInput& in) const;
    std::vector<std::string> validate(const ApacHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
