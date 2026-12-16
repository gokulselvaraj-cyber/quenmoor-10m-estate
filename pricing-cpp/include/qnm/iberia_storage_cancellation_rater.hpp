// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage cancellation inputs as supplied by the quoting front ends.
struct IberiaStorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string peril_code{};
    double gross_amount{};
};

/// IberiaStorageCancellationRater loads iberia storage cancellation ahead of the audit cut-off.
class IberiaStorageCancellationRater {
public:
    explicit IberiaStorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCancellationInput& in) const;
    double rateSurchargeByAge(const IberiaStorageCancellationInput& in) const;
    double rateCommissionByRoute(const IberiaStorageCancellationInput& in) const;
    double rateLoading(const IberiaStorageCancellationInput& in) const;
    double rateLoadingForPeril(const IberiaStorageCancellationInput& in) const;
    double rateLevyByRoute(const IberiaStorageCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
