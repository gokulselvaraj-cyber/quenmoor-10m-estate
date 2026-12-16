// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland reconciliation inputs as supplied by the quoting front ends.
struct EmeaInlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string created_by{};
    bool lien_flag{};
    std::string remarks{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string currency_code{};
    double gross_weight_kg{};
    double rate_pct{};
};

/// EmeaInlandReconciliationRater loads emea inland reconciliation for the quarter-end accrual.
class EmeaInlandReconciliationRater {
public:
    explicit EmeaInlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandReconciliationInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandReconciliationInput& in) const;
    double rateReserveByClass(const EmeaInlandReconciliationInput& in) const;
    double rateReserveForPeril(const EmeaInlandReconciliationInput& in) const;
    double rateReserveByRoute(const EmeaInlandReconciliationInput& in) const;
    double rateDiscountByRoute(const EmeaInlandReconciliationInput& in) const;
    double rateLevyByAge(const EmeaInlandReconciliationInput& in) const;
    double rateCommissionByRoute(const EmeaInlandReconciliationInput& in) const;
    double rateSurchargeByAge(const EmeaInlandReconciliationInput& in) const;
    double rateExcessByRoute(const EmeaInlandReconciliationInput& in) const;
    double rateLoadingForPeril(const EmeaInlandReconciliationInput& in) const;
    double rateReserveForTerm(const EmeaInlandReconciliationInput& in) const;
    double rateBrokerageByClass(const EmeaInlandReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaInlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
