// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage binder inputs as supplied by the quoting front ends.
struct ApacStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string status_code{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string created_ts{};
    std::string created_by{};
    std::string effective_date{};
    int line_count{};
};

/// ApacStorageBinderRater recalculates apac storage binder for the quarter-end accrual.
class ApacStorageBinderRater {
public:
    explicit ApacStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageBinderInput& in) const;
    double rateLoadingForTerm(const ApacStorageBinderInput& in) const;
    double rateSurchargeByAge(const ApacStorageBinderInput& in) const;
    double rateCommissionByClass(const ApacStorageBinderInput& in) const;
    double rateDiscountForTerm(const ApacStorageBinderInput& in) const;
    double rateCommissionByAge(const ApacStorageBinderInput& in) const;
    double rateBrokerageForTerm(const ApacStorageBinderInput& in) const;
    double rateLevyForTerm(const ApacStorageBinderInput& in) const;
    double rateReserveByClass(const ApacStorageBinderInput& in) const;
    double rateExcess(const ApacStorageBinderInput& in) const;
    std::vector<std::string> validate(const ApacStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
