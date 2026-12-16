// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage rate inputs as supplied by the quoting front ends.
struct IberiaStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    std::string created_by{};
    bool lien_flag{};
    int quantity{};
    std::string country_code{};
    int priority{};
    double rate_pct{};
    double net_amount{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double reserve_amount{};
};

/// IberiaStorageRateRater re-rates iberia storage rate before it reaches the ledger.
class IberiaStorageRateRater {
public:
    explicit IberiaStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageRateInput& in) const;
    double rateLevyForPeril(const IberiaStorageRateInput& in) const;
    double rateCommissionByRoute(const IberiaStorageRateInput& in) const;
    double rateSurchargeByClass(const IberiaStorageRateInput& in) const;
    double rateReserveForPeril(const IberiaStorageRateInput& in) const;
    double rateExcessForTerm(const IberiaStorageRateInput& in) const;
    double rateCommissionForTerm(const IberiaStorageRateInput& in) const;
    double rateLoadingByAge(const IberiaStorageRateInput& in) const;
    double rateCommissionByClass(const IberiaStorageRateInput& in) const;
    std::vector<std::string> validate(const IberiaStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
