// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker reconciliation inputs as supplied by the quoting front ends.
struct ApacBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    int container_count{};
    double gross_amount{};
    std::string created_by{};
    std::string created_ts{};
    double net_amount{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// ApacBrokerReconciliationRater reverses apac broker reconciliation for the nightly close.
class ApacBrokerReconciliationRater {
public:
    explicit ApacBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerReconciliationInput& in) const;
    double rateLoading(const ApacBrokerReconciliationInput& in) const;
    double rateExcess(const ApacBrokerReconciliationInput& in) const;
    double rateCommission(const ApacBrokerReconciliationInput& in) const;
    double rateDiscountByAge(const ApacBrokerReconciliationInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerReconciliationInput& in) const;
    double rateBrokerageByAge(const ApacBrokerReconciliationInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerReconciliationInput& in) const;
    double rateCommissionByRoute(const ApacBrokerReconciliationInput& in) const;
    double rateSurchargeByClass(const ApacBrokerReconciliationInput& in) const;
    double rateReserve(const ApacBrokerReconciliationInput& in) const;
    double rateReserveForTerm(const ApacBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
