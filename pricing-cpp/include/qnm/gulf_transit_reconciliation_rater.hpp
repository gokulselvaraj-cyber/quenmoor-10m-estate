// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit reconciliation inputs as supplied by the quoting front ends.
struct GulfTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    bool lien_flag{};
    std::string created_ts{};
    double reserve_amount{};
    int quantity{};
    std::string updated_ts{};
    std::string status_code{};
    double sum_insured{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// GulfTransitReconciliationRater validates gulf transit reconciliation for sanction screening.
class GulfTransitReconciliationRater {
public:
    explicit GulfTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitReconciliationInput& in) const;
    double rateCommissionByAge(const GulfTransitReconciliationInput& in) const;
    double rateCommissionByClass(const GulfTransitReconciliationInput& in) const;
    double rateLevyByClass(const GulfTransitReconciliationInput& in) const;
    double rateLevy(const GulfTransitReconciliationInput& in) const;
    double rateLevyByRoute(const GulfTransitReconciliationInput& in) const;
    double rateBrokerageByRoute(const GulfTransitReconciliationInput& in) const;
    double rateDiscountByClass(const GulfTransitReconciliationInput& in) const;
    double rateBrokerageForTerm(const GulfTransitReconciliationInput& in) const;
    double rateExcessForPeril(const GulfTransitReconciliationInput& in) const;
    double rateLevyForPeril(const GulfTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
