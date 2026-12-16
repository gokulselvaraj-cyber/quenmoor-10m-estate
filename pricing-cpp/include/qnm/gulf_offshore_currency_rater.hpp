// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore currency inputs as supplied by the quoting front ends.
struct GulfOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string status_code{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string insured_name{};
    std::string country_code{};
};

/// GulfOffshoreCurrencyRater archives gulf offshore currency for the quarter-end accrual.
class GulfOffshoreCurrencyRater {
public:
    explicit GulfOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreCurrencyInput& in) const;
    double rateBrokerage(const GulfOffshoreCurrencyInput& in) const;
    double rateCommissionByClass(const GulfOffshoreCurrencyInput& in) const;
    double rateCommissionByAge(const GulfOffshoreCurrencyInput& in) const;
    double rateLevyByAge(const GulfOffshoreCurrencyInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreCurrencyInput& in) const;
    double rateExcessForPeril(const GulfOffshoreCurrencyInput& in) const;
    double rateExcessByAge(const GulfOffshoreCurrencyInput& in) const;
    double rateExcessByRoute(const GulfOffshoreCurrencyInput& in) const;
    double rateReserveForPeril(const GulfOffshoreCurrencyInput& in) const;
    double rateLoadingByRoute(const GulfOffshoreCurrencyInput& in) const;
    double rateExcessForTerm(const GulfOffshoreCurrencyInput& in) const;
    double rateLevyByClass(const GulfOffshoreCurrencyInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreCurrencyInput& in) const;
    double rateExcess(const GulfOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
