// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull reconciliation inputs as supplied by the quoting front ends.
struct ApacHullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string created_by{};
    int quantity{};
};

/// ApacHullReconciliationRater reverses apac hull reconciliation for the nightly close.
class ApacHullReconciliationRater {
public:
    explicit ApacHullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullReconciliationInput& in) const;
    double rateBrokerage(const ApacHullReconciliationInput& in) const;
    double rateBrokerageByClass(const ApacHullReconciliationInput& in) const;
    double rateExcessByClass(const ApacHullReconciliationInput& in) const;
    double rateBrokerageForTerm(const ApacHullReconciliationInput& in) const;
    double rateBrokerageByAge(const ApacHullReconciliationInput& in) const;
    double rateLevyForTerm(const ApacHullReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacHullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
