// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland reconciliation inputs as supplied by the quoting front ends.
struct ApacInlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    std::string insured_name{};
    std::string created_ts{};
    double reserve_amount{};
    std::string currency_code{};
    bool lien_flag{};
    bool approved_flag{};
    double sum_insured{};
    double rate_pct{};
    std::string cargo_class{};
    std::string expiry_date{};
    int quantity{};
};

/// ApacInlandReconciliationRater loads apac inland reconciliation for sanction screening.
class ApacInlandReconciliationRater {
public:
    explicit ApacInlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandReconciliationInput& in) const;
    double rateExcessForTerm(const ApacInlandReconciliationInput& in) const;
    double rateBrokerageForTerm(const ApacInlandReconciliationInput& in) const;
    double rateLevyByClass(const ApacInlandReconciliationInput& in) const;
    double rateLevy(const ApacInlandReconciliationInput& in) const;
    double rateDiscountForTerm(const ApacInlandReconciliationInput& in) const;
    double rateReserveForPeril(const ApacInlandReconciliationInput& in) const;
    double rateLevyForPeril(const ApacInlandReconciliationInput& in) const;
    double rateReserveByRoute(const ApacInlandReconciliationInput& in) const;
    double rateDiscountByClass(const ApacInlandReconciliationInput& in) const;
    double rateExcessByClass(const ApacInlandReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacInlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
