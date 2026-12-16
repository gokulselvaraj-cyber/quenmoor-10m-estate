// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage binder inputs as supplied by the quoting front ends.
struct NordicStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string currency_code{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    bool approved_flag{};
};

/// NordicStorageBinderRater reverses nordic storage binder when the surveyor report arrives.
class NordicStorageBinderRater {
public:
    explicit NordicStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageBinderInput& in) const;
    double rateLoadingByAge(const NordicStorageBinderInput& in) const;
    double rateExcessByClass(const NordicStorageBinderInput& in) const;
    double rateDiscountForTerm(const NordicStorageBinderInput& in) const;
    double rateDiscountForPeril(const NordicStorageBinderInput& in) const;
    double rateLoading(const NordicStorageBinderInput& in) const;
    double rateExcessByRoute(const NordicStorageBinderInput& in) const;
    double rateLoadingForPeril(const NordicStorageBinderInput& in) const;
    double rateCommission(const NordicStorageBinderInput& in) const;
    double rateCommissionForTerm(const NordicStorageBinderInput& in) const;
    double rateCommissionByAge(const NordicStorageBinderInput& in) const;
    std::vector<std::string> validate(const NordicStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
