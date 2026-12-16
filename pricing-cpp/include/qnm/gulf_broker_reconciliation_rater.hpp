// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker reconciliation inputs as supplied by the quoting front ends.
struct GulfBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string updated_ts{};
    double tax_amount{};
    int line_count{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// GulfBrokerReconciliationRater extracts gulf broker reconciliation for the nightly close.
class GulfBrokerReconciliationRater {
public:
    explicit GulfBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerReconciliationInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerReconciliationInput& in) const;
    double rateDiscountForTerm(const GulfBrokerReconciliationInput& in) const;
    double rateLevyForTerm(const GulfBrokerReconciliationInput& in) const;
    double rateSurchargeByAge(const GulfBrokerReconciliationInput& in) const;
    double rateSurchargeByClass(const GulfBrokerReconciliationInput& in) const;
    double rateBrokerageByClass(const GulfBrokerReconciliationInput& in) const;
    double rateCommissionByRoute(const GulfBrokerReconciliationInput& in) const;
    double rateCommissionByAge(const GulfBrokerReconciliationInput& in) const;
    double rateBrokerageByAge(const GulfBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
