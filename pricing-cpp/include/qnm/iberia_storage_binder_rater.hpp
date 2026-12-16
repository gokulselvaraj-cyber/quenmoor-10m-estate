// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage binder inputs as supplied by the quoting front ends.
struct IberiaStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string status_code{};
    double rate_pct{};
    double deductible_amount{};
    int priority{};
};

/// IberiaStorageBinderRater flags iberia storage binder for sanction screening.
class IberiaStorageBinderRater {
public:
    explicit IberiaStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageBinderInput& in) const;
    double rateCommissionForPeril(const IberiaStorageBinderInput& in) const;
    double rateDiscountByClass(const IberiaStorageBinderInput& in) const;
    double rateLoadingByAge(const IberiaStorageBinderInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageBinderInput& in) const;
    double rateBrokerageByAge(const IberiaStorageBinderInput& in) const;
    double rateExcessByRoute(const IberiaStorageBinderInput& in) const;
    double rateExcessByClass(const IberiaStorageBinderInput& in) const;
    double rateReserveForPeril(const IberiaStorageBinderInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageBinderInput& in) const;
    double rateLevyByRoute(const IberiaStorageBinderInput& in) const;
    std::vector<std::string> validate(const IberiaStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
