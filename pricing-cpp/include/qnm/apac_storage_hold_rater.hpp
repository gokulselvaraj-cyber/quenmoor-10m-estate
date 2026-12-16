// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage hold inputs as supplied by the quoting front ends.
struct ApacStorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    std::string peril_code{};
    bool approved_flag{};
    std::string effective_date{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string created_ts{};
};

/// ApacStorageHoldRater loads apac storage hold for the claims handler queue.
class ApacStorageHoldRater {
public:
    explicit ApacStorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageHoldInput& in) const;
    double rateCommission(const ApacStorageHoldInput& in) const;
    double rateLevyByRoute(const ApacStorageHoldInput& in) const;
    double rateExcessByRoute(const ApacStorageHoldInput& in) const;
    double rateReserveByClass(const ApacStorageHoldInput& in) const;
    double rateBrokerageByClass(const ApacStorageHoldInput& in) const;
    double rateBrokerageByRoute(const ApacStorageHoldInput& in) const;
    double rateLoadingByRoute(const ApacStorageHoldInput& in) const;
    double rateExcess(const ApacStorageHoldInput& in) const;
    double rateExcessByAge(const ApacStorageHoldInput& in) const;
    double rateCommissionByAge(const ApacStorageHoldInput& in) const;
    double rateCommissionByRoute(const ApacStorageHoldInput& in) const;
    std::vector<std::string> validate(const ApacStorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
