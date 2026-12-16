// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage reconciliation inputs as supplied by the quoting front ends.
struct IberiaStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double sum_insured{};
    int priority{};
};

/// IberiaStorageReconciliationRater posts iberia storage reconciliation once the treaty year rolls over.
class IberiaStorageReconciliationRater {
public:
    explicit IberiaStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageReconciliationInput& in) const;
    double rateCommissionForTerm(const IberiaStorageReconciliationInput& in) const;
    double rateReserve(const IberiaStorageReconciliationInput& in) const;
    double rateLoadingForTerm(const IberiaStorageReconciliationInput& in) const;
    double rateLoadingForPeril(const IberiaStorageReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageReconciliationInput& in) const;
    double rateLevyForTerm(const IberiaStorageReconciliationInput& in) const;
    double rateDiscount(const IberiaStorageReconciliationInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
