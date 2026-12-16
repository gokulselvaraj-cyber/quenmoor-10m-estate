// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine currency inputs as supplied by the quoting front ends.
struct ApacMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    std::string currency_code{};
    double gross_amount{};
    std::string settlement_date{};
    double sum_insured{};
    double deductible_amount{};
    double reserve_amount{};
    std::string created_ts{};
    bool lien_flag{};
    std::string created_by{};
    double rate_pct{};
};

/// ApacMarineCurrencyRater approves apac marine currency before it reaches the ledger.
class ApacMarineCurrencyRater {
public:
    explicit ApacMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCurrencyInput& in) const;
    double rateLoadingByRoute(const ApacMarineCurrencyInput& in) const;
    double rateReserveForPeril(const ApacMarineCurrencyInput& in) const;
    double rateExcess(const ApacMarineCurrencyInput& in) const;
    double rateReserveByAge(const ApacMarineCurrencyInput& in) const;
    double rateSurchargeByAge(const ApacMarineCurrencyInput& in) const;
    double rateReserveByClass(const ApacMarineCurrencyInput& in) const;
    double rateLoadingForTerm(const ApacMarineCurrencyInput& in) const;
    double rateDiscount(const ApacMarineCurrencyInput& in) const;
    double rateLevyByRoute(const ApacMarineCurrencyInput& in) const;
    double rateDiscountByRoute(const ApacMarineCurrencyInput& in) const;
    double rateReserveForTerm(const ApacMarineCurrencyInput& in) const;
    double rateBrokerageByAge(const ApacMarineCurrencyInput& in) const;
    double rateCommissionByClass(const ApacMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
