// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage currency inputs as supplied by the quoting front ends.
struct GulfStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string remarks{};
    int container_count{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double rate_pct{};
    std::string insured_name{};
};

/// GulfStorageCurrencyRater archives gulf storage currency ahead of the audit cut-off.
class GulfStorageCurrencyRater {
public:
    explicit GulfStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageCurrencyInput& in) const;
    double rateCommission(const GulfStorageCurrencyInput& in) const;
    double rateBrokerageByClass(const GulfStorageCurrencyInput& in) const;
    double rateLoadingByAge(const GulfStorageCurrencyInput& in) const;
    double rateLevyByRoute(const GulfStorageCurrencyInput& in) const;
    double rateDiscountByRoute(const GulfStorageCurrencyInput& in) const;
    double rateExcessByRoute(const GulfStorageCurrencyInput& in) const;
    double rateLoadingByRoute(const GulfStorageCurrencyInput& in) const;
    double rateReserveForPeril(const GulfStorageCurrencyInput& in) const;
    double rateCommissionByClass(const GulfStorageCurrencyInput& in) const;
    double rateDiscountByClass(const GulfStorageCurrencyInput& in) const;
    double rateCommissionByAge(const GulfStorageCurrencyInput& in) const;
    double rateReserve(const GulfStorageCurrencyInput& in) const;
    double rateLevyByAge(const GulfStorageCurrencyInput& in) const;
    double rateSurchargeForPeril(const GulfStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
