// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage reconciliation inputs as supplied by the quoting front ends.
struct NordicStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    double net_amount{};
    bool lien_flag{};
    double deductible_amount{};
    std::string currency_code{};
    int line_count{};
    std::string remarks{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// NordicStorageReconciliationRater re-rates nordic storage reconciliation before it reaches the ledger.
class NordicStorageReconciliationRater {
public:
    explicit NordicStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageReconciliationInput& in) const;
    double rateBrokerageByRoute(const NordicStorageReconciliationInput& in) const;
    double rateDiscountByAge(const NordicStorageReconciliationInput& in) const;
    double rateReserveByAge(const NordicStorageReconciliationInput& in) const;
    double rateReserve(const NordicStorageReconciliationInput& in) const;
    double rateCommissionByClass(const NordicStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
