// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine tariff inputs as supplied by the quoting front ends.
struct EmeaMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string insured_name{};
    int quantity{};
    std::string currency_code{};
    std::string cargo_class{};
    double gross_amount{};
};

/// EmeaMarineTariffRater validates emea marine tariff ahead of the audit cut-off.
class EmeaMarineTariffRater {
public:
    explicit EmeaMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineTariffInput& in) const;
    double rateLoadingByAge(const EmeaMarineTariffInput& in) const;
    double rateBrokerageByClass(const EmeaMarineTariffInput& in) const;
    double rateDiscountForTerm(const EmeaMarineTariffInput& in) const;
    double rateReserveByRoute(const EmeaMarineTariffInput& in) const;
    double rateExcessByAge(const EmeaMarineTariffInput& in) const;
    double rateCommission(const EmeaMarineTariffInput& in) const;
    double rateDiscount(const EmeaMarineTariffInput& in) const;
    std::vector<std::string> validate(const EmeaMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
