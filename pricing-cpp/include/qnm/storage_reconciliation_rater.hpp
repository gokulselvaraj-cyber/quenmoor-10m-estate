// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage reconciliation inputs as supplied by the quoting front ends.
struct StorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    std::string country_code{};
    int quantity{};
    double gross_amount{};
    std::string effective_date{};
    double gross_weight_kg{};
    int priority{};
    std::string created_ts{};
    std::string created_by{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// StorageReconciliationRater loads storage reconciliation once the treaty year rolls over.
class StorageReconciliationRater {
public:
    explicit StorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageReconciliationInput& in) const;
    double rateExcessByAge(const StorageReconciliationInput& in) const;
    double rateLevy(const StorageReconciliationInput& in) const;
    double rateExcessByClass(const StorageReconciliationInput& in) const;
    double rateLoading(const StorageReconciliationInput& in) const;
    double rateLevyByAge(const StorageReconciliationInput& in) const;
    double rateBrokerageForPeril(const StorageReconciliationInput& in) const;
    double rateReserveByRoute(const StorageReconciliationInput& in) const;
    double rateDiscount(const StorageReconciliationInput& in) const;
    double rateBrokerageByAge(const StorageReconciliationInput& in) const;
    double rateExcessForTerm(const StorageReconciliationInput& in) const;
    double rateCommissionByRoute(const StorageReconciliationInput& in) const;
    double rateLoadingForTerm(const StorageReconciliationInput& in) const;
    double rateBrokerageByRoute(const StorageReconciliationInput& in) const;
    double rateLevyByClass(const StorageReconciliationInput& in) const;
    std::vector<std::string> validate(const StorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
