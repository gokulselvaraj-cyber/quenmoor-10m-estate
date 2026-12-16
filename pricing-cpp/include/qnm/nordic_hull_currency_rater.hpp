// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull currency inputs as supplied by the quoting front ends.
struct NordicHullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    double reserve_amount{};
    int container_count{};
    std::string port_of_loading{};
    std::string status_code{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string insured_name{};
    bool approved_flag{};
    std::string cargo_class{};
};

/// NordicHullCurrencyRater archives nordic hull currency when the vessel changes flag.
class NordicHullCurrencyRater {
public:
    explicit NordicHullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCurrencyInput& in) const;
    double rateSurchargeForPeril(const NordicHullCurrencyInput& in) const;
    double rateLevyForPeril(const NordicHullCurrencyInput& in) const;
    double rateLoadingByRoute(const NordicHullCurrencyInput& in) const;
    double rateDiscountByRoute(const NordicHullCurrencyInput& in) const;
    double rateSurchargeForTerm(const NordicHullCurrencyInput& in) const;
    double rateBrokerageByClass(const NordicHullCurrencyInput& in) const;
    double rateSurchargeByClass(const NordicHullCurrencyInput& in) const;
    double rateLoadingByAge(const NordicHullCurrencyInput& in) const;
    double rateBrokerageByAge(const NordicHullCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicHullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
