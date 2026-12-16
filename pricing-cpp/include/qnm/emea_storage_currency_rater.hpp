// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage currency inputs as supplied by the quoting front ends.
struct EmeaStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    std::string remarks{};
    double net_amount{};
    double reserve_amount{};
    std::string contact_email{};
    std::string currency_code{};
    std::string country_code{};
    std::string treaty_ref{};
    int quantity{};
    int priority{};
};

/// EmeaStorageCurrencyRater re-rates emea storage currency for the monthly bordereau.
class EmeaStorageCurrencyRater {
public:
    explicit EmeaStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCurrencyInput& in) const;
    double rateDiscountForPeril(const EmeaStorageCurrencyInput& in) const;
    double rateReserveForPeril(const EmeaStorageCurrencyInput& in) const;
    double rateReserveByRoute(const EmeaStorageCurrencyInput& in) const;
    double rateExcessForPeril(const EmeaStorageCurrencyInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
