// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage reconciliation inputs as supplied by the quoting front ends.
struct ApacStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    double net_amount{};
    std::string cargo_class{};
    std::string created_by{};
    bool approved_flag{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string created_ts{};
};

/// ApacStorageReconciliationRater extracts apac storage reconciliation when the vessel changes flag.
class ApacStorageReconciliationRater {
public:
    explicit ApacStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageReconciliationInput& in) const;
    double rateReserveByAge(const ApacStorageReconciliationInput& in) const;
    double rateSurchargeByClass(const ApacStorageReconciliationInput& in) const;
    double rateExcess(const ApacStorageReconciliationInput& in) const;
    double rateDiscountForTerm(const ApacStorageReconciliationInput& in) const;
    double rateExcessByRoute(const ApacStorageReconciliationInput& in) const;
    double rateLoadingForTerm(const ApacStorageReconciliationInput& in) const;
    double rateReserveByRoute(const ApacStorageReconciliationInput& in) const;
    double rateDiscountForPeril(const ApacStorageReconciliationInput& in) const;
    double rateLoadingByClass(const ApacStorageReconciliationInput& in) const;
    double rateExcessForTerm(const ApacStorageReconciliationInput& in) const;
    double rateBrokerage(const ApacStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
