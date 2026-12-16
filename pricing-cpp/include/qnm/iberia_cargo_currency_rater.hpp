// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo currency inputs as supplied by the quoting front ends.
struct IberiaCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double tax_amount{};
    std::string country_code{};
    std::string settlement_date{};
    std::string remarks{};
    double sum_insured{};
    std::string created_ts{};
    int container_count{};
    std::string expiry_date{};
};

/// IberiaCargoCurrencyRater loads iberia cargo currency once the treaty year rolls over.
class IberiaCargoCurrencyRater {
public:
    explicit IberiaCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCurrencyInput& in) const;
    double rateCommissionByAge(const IberiaCargoCurrencyInput& in) const;
    double rateDiscountForTerm(const IberiaCargoCurrencyInput& in) const;
    double rateSurcharge(const IberiaCargoCurrencyInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoCurrencyInput& in) const;
    double rateDiscount(const IberiaCargoCurrencyInput& in) const;
    double rateReserve(const IberiaCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
