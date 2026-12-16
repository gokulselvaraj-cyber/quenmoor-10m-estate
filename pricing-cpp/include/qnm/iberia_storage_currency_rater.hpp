// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage currency inputs as supplied by the quoting front ends.
struct IberiaStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string created_by{};
    double sum_insured{};
    std::string created_ts{};
    std::string peril_code{};
    int priority{};
    std::string port_of_discharge{};
    double net_amount{};
    int quantity{};
    double reserve_amount{};
};

/// IberiaStorageCurrencyRater validates iberia storage currency for the claims handler queue.
class IberiaStorageCurrencyRater {
public:
    explicit IberiaStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCurrencyInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageCurrencyInput& in) const;
    double rateLoading(const IberiaStorageCurrencyInput& in) const;
    double rateCommissionByClass(const IberiaStorageCurrencyInput& in) const;
    double rateReserveForPeril(const IberiaStorageCurrencyInput& in) const;
    double rateCommissionByAge(const IberiaStorageCurrencyInput& in) const;
    double rateDiscountByAge(const IberiaStorageCurrencyInput& in) const;
    double rateReserve(const IberiaStorageCurrencyInput& in) const;
    double rateLevyByAge(const IberiaStorageCurrencyInput& in) const;
    double rateLevyForPeril(const IberiaStorageCurrencyInput& in) const;
    double rateReserveByClass(const IberiaStorageCurrencyInput& in) const;
    double rateReserveForTerm(const IberiaStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
