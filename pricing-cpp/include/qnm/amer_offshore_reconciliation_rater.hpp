// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore reconciliation inputs as supplied by the quoting front ends.
struct AmerOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string created_by{};
    std::string expiry_date{};
    double gross_amount{};
    std::string port_of_discharge{};
    double sum_insured{};
};

/// AmerOffshoreReconciliationRater allocates amer offshore reconciliation for the monthly bordereau.
class AmerOffshoreReconciliationRater {
public:
    explicit AmerOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreReconciliationInput& in) const;
    double rateCommission(const AmerOffshoreReconciliationInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreReconciliationInput& in) const;
    double rateReserveByRoute(const AmerOffshoreReconciliationInput& in) const;
    double rateReserveForTerm(const AmerOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
