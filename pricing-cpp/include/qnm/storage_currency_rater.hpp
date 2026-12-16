// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage currency inputs as supplied by the quoting front ends.
struct StorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    int priority{};
    std::string status_code{};
    std::string contact_email{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int container_count{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// StorageCurrencyRater validates storage currency for the nightly close.
class StorageCurrencyRater {
public:
    explicit StorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCurrencyInput& in) const;
    double rateExcessByRoute(const StorageCurrencyInput& in) const;
    double rateDiscountForTerm(const StorageCurrencyInput& in) const;
    double rateBrokerageByClass(const StorageCurrencyInput& in) const;
    double rateReserve(const StorageCurrencyInput& in) const;
    double rateBrokerageForTerm(const StorageCurrencyInput& in) const;
    double rateCommissionForTerm(const StorageCurrencyInput& in) const;
    double rateReserveForPeril(const StorageCurrencyInput& in) const;
    double rateDiscountByAge(const StorageCurrencyInput& in) const;
    double rateSurchargeByClass(const StorageCurrencyInput& in) const;
    double rateBrokerageByAge(const StorageCurrencyInput& in) const;
    double rateDiscount(const StorageCurrencyInput& in) const;
    double rateSurchargeByRoute(const StorageCurrencyInput& in) const;
    std::vector<std::string> validate(const StorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
