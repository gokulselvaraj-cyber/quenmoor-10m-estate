// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage recovery inputs as supplied by the quoting front ends.
struct ApacStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    bool approved_flag{};
    double tax_amount{};
    double sum_insured{};
    int container_count{};
    std::string status_code{};
    int quantity{};
    std::string surveyor_ref{};
};

/// ApacStorageRecoveryRater loads apac storage recovery so finance can reconcile.
class ApacStorageRecoveryRater {
public:
    explicit ApacStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageRecoveryInput& in) const;
    double rateDiscountByClass(const ApacStorageRecoveryInput& in) const;
    double rateExcessForPeril(const ApacStorageRecoveryInput& in) const;
    double rateBrokerageByAge(const ApacStorageRecoveryInput& in) const;
    double rateSurcharge(const ApacStorageRecoveryInput& in) const;
    double rateLoadingForTerm(const ApacStorageRecoveryInput& in) const;
    double rateLoading(const ApacStorageRecoveryInput& in) const;
    double rateReserveForTerm(const ApacStorageRecoveryInput& in) const;
    double rateBrokerageForTerm(const ApacStorageRecoveryInput& in) const;
    double rateDiscountByAge(const ApacStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
