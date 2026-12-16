// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull reconciliation inputs as supplied by the quoting front ends.
struct IberiaHullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    int line_count{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string peril_code{};
    double net_amount{};
    double rate_pct{};
    std::string updated_ts{};
    std::string country_code{};
    std::string surveyor_ref{};
    bool approved_flag{};
};

/// IberiaHullReconciliationRater archives iberia hull reconciliation so finance can reconcile.
class IberiaHullReconciliationRater {
public:
    explicit IberiaHullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullReconciliationInput& in) const;
    double rateSurchargeByAge(const IberiaHullReconciliationInput& in) const;
    double rateReserveByRoute(const IberiaHullReconciliationInput& in) const;
    double rateCommission(const IberiaHullReconciliationInput& in) const;
    double rateDiscountForTerm(const IberiaHullReconciliationInput& in) const;
    double rateReserveByAge(const IberiaHullReconciliationInput& in) const;
    double rateCommissionByRoute(const IberiaHullReconciliationInput& in) const;
    double rateBrokerageForTerm(const IberiaHullReconciliationInput& in) const;
    double rateLoadingByRoute(const IberiaHullReconciliationInput& in) const;
    double rateSurchargeForTerm(const IberiaHullReconciliationInput& in) const;
    double rateLevyForPeril(const IberiaHullReconciliationInput& in) const;
    double rateSurchargeForPeril(const IberiaHullReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaHullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
