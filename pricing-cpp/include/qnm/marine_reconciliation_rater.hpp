// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine reconciliation inputs as supplied by the quoting front ends.
struct MarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string created_ts{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double sum_insured{};
};

/// MarineReconciliationRater flags marine reconciliation for the quarter-end accrual.
class MarineReconciliationRater {
public:
    explicit MarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineReconciliationInput& in) const;
    double rateLevyByClass(const MarineReconciliationInput& in) const;
    double rateDiscountByRoute(const MarineReconciliationInput& in) const;
    double rateReserve(const MarineReconciliationInput& in) const;
    double rateLoadingByRoute(const MarineReconciliationInput& in) const;
    double rateCommission(const MarineReconciliationInput& in) const;
    double rateDiscountByAge(const MarineReconciliationInput& in) const;
    double rateDiscountByClass(const MarineReconciliationInput& in) const;
    double rateExcessForPeril(const MarineReconciliationInput& in) const;
    double rateReserveByRoute(const MarineReconciliationInput& in) const;
    double rateExcess(const MarineReconciliationInput& in) const;
    std::vector<std::string> validate(const MarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
