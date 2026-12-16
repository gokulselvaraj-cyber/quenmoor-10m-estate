// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage instalment inputs as supplied by the quoting front ends.
struct IberiaStorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    std::string effective_date{};
    double sum_insured{};
    int quantity{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string settlement_date{};
    int priority{};
    std::string status_code{};
};

/// IberiaStorageInstalmentRater extracts iberia storage instalment so finance can reconcile.
class IberiaStorageInstalmentRater {
public:
    explicit IberiaStorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageInstalmentInput& in) const;
    double rateReserve(const IberiaStorageInstalmentInput& in) const;
    double rateSurchargeByClass(const IberiaStorageInstalmentInput& in) const;
    double rateDiscountForTerm(const IberiaStorageInstalmentInput& in) const;
    double rateLoading(const IberiaStorageInstalmentInput& in) const;
    double rateCommissionForPeril(const IberiaStorageInstalmentInput& in) const;
    double rateCommission(const IberiaStorageInstalmentInput& in) const;
    double rateLoadingForTerm(const IberiaStorageInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaStorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
