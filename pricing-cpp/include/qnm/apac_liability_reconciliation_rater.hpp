// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability reconciliation inputs as supplied by the quoting front ends.
struct ApacLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string country_code{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string contact_email{};
    int line_count{};
    int quantity{};
    double gross_weight_kg{};
};

/// ApacLiabilityReconciliationRater re-rates apac liability reconciliation when the surveyor report arrives.
class ApacLiabilityReconciliationRater {
public:
    explicit ApacLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityReconciliationInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityReconciliationInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityReconciliationInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityReconciliationInput& in) const;
    double rateDiscount(const ApacLiabilityReconciliationInput& in) const;
    double rateLoadingByClass(const ApacLiabilityReconciliationInput& in) const;
    double rateExcessByAge(const ApacLiabilityReconciliationInput& in) const;
    double rateReserveByRoute(const ApacLiabilityReconciliationInput& in) const;
    double rateExcessByClass(const ApacLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
