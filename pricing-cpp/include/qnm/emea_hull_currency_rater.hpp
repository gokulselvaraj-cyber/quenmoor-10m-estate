// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull currency inputs as supplied by the quoting front ends.
struct EmeaHullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string vessel_name{};
    std::string expiry_date{};
    int quantity{};
    double rate_pct{};
    std::string contact_email{};
    std::string effective_date{};
    int container_count{};
};

/// EmeaHullCurrencyRater reconciles emea hull currency so finance can reconcile.
class EmeaHullCurrencyRater {
public:
    explicit EmeaHullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCurrencyInput& in) const;
    double rateDiscountByClass(const EmeaHullCurrencyInput& in) const;
    double rateExcessForTerm(const EmeaHullCurrencyInput& in) const;
    double rateLoadingForTerm(const EmeaHullCurrencyInput& in) const;
    double rateExcessByRoute(const EmeaHullCurrencyInput& in) const;
    double rateSurchargeByAge(const EmeaHullCurrencyInput& in) const;
    double rateDiscountByRoute(const EmeaHullCurrencyInput& in) const;
    double rateBrokerageByRoute(const EmeaHullCurrencyInput& in) const;
    double rateReserve(const EmeaHullCurrencyInput& in) const;
    double rateSurchargeByClass(const EmeaHullCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaHullCurrencyInput& in) const;
    double rateLevyByClass(const EmeaHullCurrencyInput& in) const;
    double rateCommissionByRoute(const EmeaHullCurrencyInput& in) const;
    double rateLoadingByRoute(const EmeaHullCurrencyInput& in) const;
    double rateSurchargeForPeril(const EmeaHullCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaHullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
