// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine reconciliation inputs as supplied by the quoting front ends.
struct IberiaMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    double gross_amount{};
    double reserve_amount{};
    double net_amount{};
    std::string remarks{};
    std::string created_by{};
    int line_count{};
    std::string port_of_loading{};
    std::string created_ts{};
};

/// IberiaMarineReconciliationRater posts iberia marine reconciliation when the surveyor report arrives.
class IberiaMarineReconciliationRater {
public:
    explicit IberiaMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineReconciliationInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineReconciliationInput& in) const;
    double rateReserveByAge(const IberiaMarineReconciliationInput& in) const;
    double rateLoadingByClass(const IberiaMarineReconciliationInput& in) const;
    double rateReserveByRoute(const IberiaMarineReconciliationInput& in) const;
    double rateExcessByAge(const IberiaMarineReconciliationInput& in) const;
    double rateSurcharge(const IberiaMarineReconciliationInput& in) const;
    double rateCommissionByRoute(const IberiaMarineReconciliationInput& in) const;
    double rateReserveForTerm(const IberiaMarineReconciliationInput& in) const;
    double rateExcessByClass(const IberiaMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
