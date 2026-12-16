// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo currency inputs as supplied by the quoting front ends.
struct EmeaCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string country_code{};
    int quantity{};
    double tax_amount{};
    std::string voyage_ref{};
};

/// EmeaCargoCurrencyRater reconciles emea cargo currency when the surveyor report arrives.
class EmeaCargoCurrencyRater {
public:
    explicit EmeaCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCurrencyInput& in) const;
    double rateLevyByClass(const EmeaCargoCurrencyInput& in) const;
    double rateDiscountForPeril(const EmeaCargoCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaCargoCurrencyInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoCurrencyInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoCurrencyInput& in) const;
    double rateLevyForPeril(const EmeaCargoCurrencyInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoCurrencyInput& in) const;
    double rateDiscount(const EmeaCargoCurrencyInput& in) const;
    double rateDiscountByRoute(const EmeaCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
