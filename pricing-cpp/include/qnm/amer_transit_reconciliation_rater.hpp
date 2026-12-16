// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit reconciliation inputs as supplied by the quoting front ends.
struct AmerTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    double rate_pct{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string created_by{};
    int container_count{};
    bool lien_flag{};
    std::string expiry_date{};
};

/// AmerTransitReconciliationRater approves amer transit reconciliation when the surveyor report arrives.
class AmerTransitReconciliationRater {
public:
    explicit AmerTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitReconciliationInput& in) const;
    double rateLoadingForTerm(const AmerTransitReconciliationInput& in) const;
    double rateExcessByAge(const AmerTransitReconciliationInput& in) const;
    double rateReserveByRoute(const AmerTransitReconciliationInput& in) const;
    double rateCommissionByAge(const AmerTransitReconciliationInput& in) const;
    double rateCommissionForPeril(const AmerTransitReconciliationInput& in) const;
    double rateExcessByClass(const AmerTransitReconciliationInput& in) const;
    double rateLevyByRoute(const AmerTransitReconciliationInput& in) const;
    double rateCommission(const AmerTransitReconciliationInput& in) const;
    double rateSurchargeByRoute(const AmerTransitReconciliationInput& in) const;
    double rateLoading(const AmerTransitReconciliationInput& in) const;
    double rateReserveByClass(const AmerTransitReconciliationInput& in) const;
    double rateLoadingByClass(const AmerTransitReconciliationInput& in) const;
    double rateCommissionByRoute(const AmerTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
