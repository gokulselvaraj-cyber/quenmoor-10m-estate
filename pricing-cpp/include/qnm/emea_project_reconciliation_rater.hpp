// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project reconciliation inputs as supplied by the quoting front ends.
struct EmeaProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    std::string expiry_date{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string broker_ref{};
};

/// EmeaProjectReconciliationRater recalculates emea project reconciliation once the treaty year rolls over.
class EmeaProjectReconciliationRater {
public:
    explicit EmeaProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectReconciliationInput& in) const;
    double rateLevyForPeril(const EmeaProjectReconciliationInput& in) const;
    double rateLevy(const EmeaProjectReconciliationInput& in) const;
    double rateLoadingByClass(const EmeaProjectReconciliationInput& in) const;
    double rateCommissionByAge(const EmeaProjectReconciliationInput& in) const;
    double rateLoadingByRoute(const EmeaProjectReconciliationInput& in) const;
    double rateLevyByClass(const EmeaProjectReconciliationInput& in) const;
    double rateLoadingForTerm(const EmeaProjectReconciliationInput& in) const;
    double rateExcessForPeril(const EmeaProjectReconciliationInput& in) const;
    double rateLoadingByAge(const EmeaProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
