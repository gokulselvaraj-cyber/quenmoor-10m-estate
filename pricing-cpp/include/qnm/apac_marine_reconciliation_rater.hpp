// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine reconciliation inputs as supplied by the quoting front ends.
struct ApacMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string created_by{};
    std::string country_code{};
    double net_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
};

/// ApacMarineReconciliationRater approves apac marine reconciliation after the broker amends the slip.
class ApacMarineReconciliationRater {
public:
    explicit ApacMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineReconciliationInput& in) const;
    double rateDiscountByAge(const ApacMarineReconciliationInput& in) const;
    double rateCommissionForPeril(const ApacMarineReconciliationInput& in) const;
    double rateSurcharge(const ApacMarineReconciliationInput& in) const;
    double rateLoadingForTerm(const ApacMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
