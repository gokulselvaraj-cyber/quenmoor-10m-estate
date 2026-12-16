// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage reconciliation inputs as supplied by the quoting front ends.
struct EmeaStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    double deductible_amount{};
    std::string status_code{};
    bool approved_flag{};
    std::string effective_date{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string remarks{};
    std::string currency_code{};
    double tax_amount{};
};

/// EmeaStorageReconciliationRater screens emea storage reconciliation ahead of the audit cut-off.
class EmeaStorageReconciliationRater {
public:
    explicit EmeaStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageReconciliationInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageReconciliationInput& in) const;
    double rateBrokerageByClass(const EmeaStorageReconciliationInput& in) const;
    double rateSurchargeByClass(const EmeaStorageReconciliationInput& in) const;
    double rateLevyByClass(const EmeaStorageReconciliationInput& in) const;
    double rateReserveForPeril(const EmeaStorageReconciliationInput& in) const;
    double rateLevyByRoute(const EmeaStorageReconciliationInput& in) const;
    double rateReserve(const EmeaStorageReconciliationInput& in) const;
    double rateReserveByClass(const EmeaStorageReconciliationInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageReconciliationInput& in) const;
    double rateBrokerage(const EmeaStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
