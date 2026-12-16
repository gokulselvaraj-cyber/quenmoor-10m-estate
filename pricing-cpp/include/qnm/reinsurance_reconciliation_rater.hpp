// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance reconciliation inputs as supplied by the quoting front ends.
struct ReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string updated_ts{};
    double reserve_amount{};
    double rate_pct{};
    std::string status_code{};
    std::string currency_code{};
    std::string peril_code{};
    bool cancelled_flag{};
    bool lien_flag{};
    int line_count{};
};

/// ReinsuranceReconciliationRater re-rates reinsurance reconciliation after the broker amends the slip.
class ReinsuranceReconciliationRater {
public:
    explicit ReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceReconciliationInput& in) const;
    double rateDiscountByRoute(const ReinsuranceReconciliationInput& in) const;
    double rateCommissionForTerm(const ReinsuranceReconciliationInput& in) const;
    double rateBrokerageByClass(const ReinsuranceReconciliationInput& in) const;
    double rateExcessForPeril(const ReinsuranceReconciliationInput& in) const;
    double rateLevyByRoute(const ReinsuranceReconciliationInput& in) const;
    double rateCommissionByRoute(const ReinsuranceReconciliationInput& in) const;
    double rateReserveByRoute(const ReinsuranceReconciliationInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceReconciliationInput& in) const;
    double rateLoadingByAge(const ReinsuranceReconciliationInput& in) const;
    double rateLevyByAge(const ReinsuranceReconciliationInput& in) const;
    double rateSurcharge(const ReinsuranceReconciliationInput& in) const;
    double rateExcess(const ReinsuranceReconciliationInput& in) const;
    double rateLevy(const ReinsuranceReconciliationInput& in) const;
    double rateCommissionByAge(const ReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const ReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
