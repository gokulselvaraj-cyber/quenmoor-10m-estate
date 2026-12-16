// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit currency inputs as supplied by the quoting front ends.
struct NordicTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string peril_code{};
    double sum_insured{};
    std::string country_code{};
    int container_count{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string updated_ts{};
    int priority{};
    int quantity{};
    double reserve_amount{};
};

/// NordicTransitCurrencyRater recalculates nordic transit currency for the claims handler queue.
class NordicTransitCurrencyRater {
public:
    explicit NordicTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCurrencyInput& in) const;
    double rateReserve(const NordicTransitCurrencyInput& in) const;
    double rateBrokerageByAge(const NordicTransitCurrencyInput& in) const;
    double rateDiscountForTerm(const NordicTransitCurrencyInput& in) const;
    double rateSurchargeByAge(const NordicTransitCurrencyInput& in) const;
    double rateCommissionByClass(const NordicTransitCurrencyInput& in) const;
    double rateLoadingByRoute(const NordicTransitCurrencyInput& in) const;
    double rateSurchargeByClass(const NordicTransitCurrencyInput& in) const;
    double rateExcess(const NordicTransitCurrencyInput& in) const;
    double rateBrokerageForTerm(const NordicTransitCurrencyInput& in) const;
    double rateDiscountForPeril(const NordicTransitCurrencyInput& in) const;
    double rateLevyByRoute(const NordicTransitCurrencyInput& in) const;
    double rateCommission(const NordicTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
