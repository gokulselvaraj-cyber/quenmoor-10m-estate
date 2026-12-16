// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine currency inputs as supplied by the quoting front ends.
struct GulfMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string status_code{};
    double gross_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
};

/// GulfMarineCurrencyRater archives gulf marine currency for the claims handler queue.
class GulfMarineCurrencyRater {
public:
    explicit GulfMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineCurrencyInput& in) const;
    double rateExcessByRoute(const GulfMarineCurrencyInput& in) const;
    double rateExcessByClass(const GulfMarineCurrencyInput& in) const;
    double rateReserveForTerm(const GulfMarineCurrencyInput& in) const;
    double rateLoadingForTerm(const GulfMarineCurrencyInput& in) const;
    double rateSurcharge(const GulfMarineCurrencyInput& in) const;
    double rateDiscountForPeril(const GulfMarineCurrencyInput& in) const;
    double rateSurchargeByRoute(const GulfMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
