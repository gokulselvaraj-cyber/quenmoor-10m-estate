// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore reconciliation inputs as supplied by the quoting front ends.
struct ApacOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    int quantity{};
    double gross_amount{};
    std::string country_code{};
    std::string status_code{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
};

/// ApacOffshoreReconciliationRater allocates apac offshore reconciliation for the quarter-end accrual.
class ApacOffshoreReconciliationRater {
public:
    explicit ApacOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreReconciliationInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreReconciliationInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreReconciliationInput& in) const;
    double rateLevy(const ApacOffshoreReconciliationInput& in) const;
    double rateReserveByAge(const ApacOffshoreReconciliationInput& in) const;
    double rateLoadingByClass(const ApacOffshoreReconciliationInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreReconciliationInput& in) const;
    double rateCommission(const ApacOffshoreReconciliationInput& in) const;
    double rateLoadingByAge(const ApacOffshoreReconciliationInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreReconciliationInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreReconciliationInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
