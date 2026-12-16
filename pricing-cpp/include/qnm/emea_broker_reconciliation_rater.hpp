// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker reconciliation inputs as supplied by the quoting front ends.
struct EmeaBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    bool approved_flag{};
    double tax_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string insured_name{};
    int priority{};
    std::string surveyor_ref{};
};

/// EmeaBrokerReconciliationRater validates emea broker reconciliation for the quarter-end accrual.
class EmeaBrokerReconciliationRater {
public:
    explicit EmeaBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerReconciliationInput& in) const;
    double rateCommission(const EmeaBrokerReconciliationInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerReconciliationInput& in) const;
    double rateReserve(const EmeaBrokerReconciliationInput& in) const;
    double rateLevyByRoute(const EmeaBrokerReconciliationInput& in) const;
    double rateLevyForPeril(const EmeaBrokerReconciliationInput& in) const;
    double rateDiscount(const EmeaBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
