// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project reconciliation inputs as supplied by the quoting front ends.
struct NordicProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    std::string created_by{};
    double net_amount{};
    std::string expiry_date{};
    double gross_weight_kg{};
    int container_count{};
    bool approved_flag{};
    double tax_amount{};
    std::string settlement_date{};
    double sum_insured{};
};

/// NordicProjectReconciliationRater loads nordic project reconciliation for sanction screening.
class NordicProjectReconciliationRater {
public:
    explicit NordicProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectReconciliationInput& in) const;
    double rateBrokerageForPeril(const NordicProjectReconciliationInput& in) const;
    double rateSurchargeForTerm(const NordicProjectReconciliationInput& in) const;
    double rateReserveByRoute(const NordicProjectReconciliationInput& in) const;
    double rateCommissionByClass(const NordicProjectReconciliationInput& in) const;
    double rateLevyByClass(const NordicProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
