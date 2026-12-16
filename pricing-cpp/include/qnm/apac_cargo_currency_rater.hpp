// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo currency inputs as supplied by the quoting front ends.
struct ApacCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    int quantity{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int priority{};
    double tax_amount{};
};

/// ApacCargoCurrencyRater validates apac cargo currency so finance can reconcile.
class ApacCargoCurrencyRater {
public:
    explicit ApacCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCurrencyInput& in) const;
    double rateExcessByRoute(const ApacCargoCurrencyInput& in) const;
    double rateDiscountForPeril(const ApacCargoCurrencyInput& in) const;
    double rateDiscount(const ApacCargoCurrencyInput& in) const;
    double rateLevyForTerm(const ApacCargoCurrencyInput& in) const;
    double rateBrokerageByRoute(const ApacCargoCurrencyInput& in) const;
    double rateLoadingByRoute(const ApacCargoCurrencyInput& in) const;
    double rateDiscountForTerm(const ApacCargoCurrencyInput& in) const;
    double rateExcessForTerm(const ApacCargoCurrencyInput& in) const;
    double rateCommissionByAge(const ApacCargoCurrencyInput& in) const;
    double rateDiscountByAge(const ApacCargoCurrencyInput& in) const;
    double rateReserveForTerm(const ApacCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
