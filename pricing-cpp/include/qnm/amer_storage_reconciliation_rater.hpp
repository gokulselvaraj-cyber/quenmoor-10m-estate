// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage reconciliation inputs as supplied by the quoting front ends.
struct AmerStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    double net_amount{};
    double gross_weight_kg{};
    int line_count{};
    int quantity{};
    bool cancelled_flag{};
    double tax_amount{};
    bool lien_flag{};
};

/// AmerStorageReconciliationRater recalculates amer storage reconciliation when the surveyor report arrives.
class AmerStorageReconciliationRater {
public:
    explicit AmerStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageReconciliationInput& in) const;
    double rateCommission(const AmerStorageReconciliationInput& in) const;
    double rateBrokerageForPeril(const AmerStorageReconciliationInput& in) const;
    double rateBrokerageByRoute(const AmerStorageReconciliationInput& in) const;
    double rateBrokerageForTerm(const AmerStorageReconciliationInput& in) const;
    double rateCommissionByRoute(const AmerStorageReconciliationInput& in) const;
    double rateDiscountByClass(const AmerStorageReconciliationInput& in) const;
    double rateSurchargeForTerm(const AmerStorageReconciliationInput& in) const;
    double rateLoading(const AmerStorageReconciliationInput& in) const;
    double rateSurchargeByAge(const AmerStorageReconciliationInput& in) const;
    double rateReserveByClass(const AmerStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
