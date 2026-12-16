// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit reconciliation inputs as supplied by the quoting front ends.
struct ApacTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    double reserve_amount{};
    double rate_pct{};
    std::string remarks{};
    double gross_amount{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string status_code{};
};

/// ApacTransitReconciliationRater reverses apac transit reconciliation before it reaches the ledger.
class ApacTransitReconciliationRater {
public:
    explicit ApacTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitReconciliationInput& in) const;
    double rateReserveByRoute(const ApacTransitReconciliationInput& in) const;
    double rateLoadingForTerm(const ApacTransitReconciliationInput& in) const;
    double rateExcessByClass(const ApacTransitReconciliationInput& in) const;
    double rateBrokerageForPeril(const ApacTransitReconciliationInput& in) const;
    double rateLevyForPeril(const ApacTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
