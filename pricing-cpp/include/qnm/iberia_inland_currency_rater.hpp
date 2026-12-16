// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland currency inputs as supplied by the quoting front ends.
struct IberiaInlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    std::string country_code{};
    int container_count{};
    int priority{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// IberiaInlandCurrencyRater archives iberia inland currency so finance can reconcile.
class IberiaInlandCurrencyRater {
public:
    explicit IberiaInlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCurrencyInput& in) const;
    double rateExcessByClass(const IberiaInlandCurrencyInput& in) const;
    double rateBrokerage(const IberiaInlandCurrencyInput& in) const;
    double rateLoadingByClass(const IberiaInlandCurrencyInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandCurrencyInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandCurrencyInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandCurrencyInput& in) const;
    double rateSurcharge(const IberiaInlandCurrencyInput& in) const;
    double rateCommissionByClass(const IberiaInlandCurrencyInput& in) const;
    double rateExcessForPeril(const IberiaInlandCurrencyInput& in) const;
    double rateDiscountByClass(const IberiaInlandCurrencyInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
