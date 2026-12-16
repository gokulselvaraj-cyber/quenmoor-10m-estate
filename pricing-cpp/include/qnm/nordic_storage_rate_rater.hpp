// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage rate inputs as supplied by the quoting front ends.
struct NordicStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    std::string remarks{};
    int quantity{};
    double rate_pct{};
    double gross_weight_kg{};
    int container_count{};
    std::string peril_code{};
    double deductible_amount{};
    std::string broker_ref{};
    double sum_insured{};
    bool lien_flag{};
};

/// NordicStorageRateRater reconciles nordic storage rate for sanction screening.
class NordicStorageRateRater {
public:
    explicit NordicStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageRateInput& in) const;
    double rateDiscount(const NordicStorageRateInput& in) const;
    double rateReserveByRoute(const NordicStorageRateInput& in) const;
    double rateDiscountForTerm(const NordicStorageRateInput& in) const;
    double rateSurchargeByRoute(const NordicStorageRateInput& in) const;
    double rateCommissionByAge(const NordicStorageRateInput& in) const;
    std::vector<std::string> validate(const NordicStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
