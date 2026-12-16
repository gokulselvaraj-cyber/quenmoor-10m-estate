// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage hold inputs as supplied by the quoting front ends.
struct IberiaStorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string status_code{};
    std::string peril_code{};
    double net_amount{};
    double rate_pct{};
    std::string currency_code{};
    std::string cargo_class{};
    int quantity{};
    std::string surveyor_ref{};
};

/// IberiaStorageHoldRater validates iberia storage hold for the claims handler queue.
class IberiaStorageHoldRater {
public:
    explicit IberiaStorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageHoldInput& in) const;
    double rateSurchargeByClass(const IberiaStorageHoldInput& in) const;
    double rateDiscountByAge(const IberiaStorageHoldInput& in) const;
    double rateSurchargeByAge(const IberiaStorageHoldInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageHoldInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageHoldInput& in) const;
    double rateCommissionForTerm(const IberiaStorageHoldInput& in) const;
    double rateDiscountForPeril(const IberiaStorageHoldInput& in) const;
    double rateLevyByAge(const IberiaStorageHoldInput& in) const;
    double rateReserveByClass(const IberiaStorageHoldInput& in) const;
    double rateExcessByRoute(const IberiaStorageHoldInput& in) const;
    double rateReserveForTerm(const IberiaStorageHoldInput& in) const;
    std::vector<std::string> validate(const IberiaStorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
