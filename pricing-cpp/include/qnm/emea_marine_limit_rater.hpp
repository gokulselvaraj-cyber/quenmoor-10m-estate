// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine limit inputs as supplied by the quoting front ends.
struct EmeaMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string broker_ref{};
    int quantity{};
    std::string currency_code{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string remarks{};
    double net_amount{};
};

/// EmeaMarineLimitRater enriches emea marine limit when the vessel changes flag.
class EmeaMarineLimitRater {
public:
    explicit EmeaMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineLimitInput& in) const;
    double rateDiscountForPeril(const EmeaMarineLimitInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineLimitInput& in) const;
    double rateReserveByClass(const EmeaMarineLimitInput& in) const;
    double rateLoading(const EmeaMarineLimitInput& in) const;
    double rateLevy(const EmeaMarineLimitInput& in) const;
    double rateCommissionForPeril(const EmeaMarineLimitInput& in) const;
    double rateLevyForTerm(const EmeaMarineLimitInput& in) const;
    double rateExcessByClass(const EmeaMarineLimitInput& in) const;
    double rateLoadingByRoute(const EmeaMarineLimitInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineLimitInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineLimitInput& in) const;
    double rateReserveForTerm(const EmeaMarineLimitInput& in) const;
    double rateExcessByAge(const EmeaMarineLimitInput& in) const;
    double rateBrokerage(const EmeaMarineLimitInput& in) const;
    std::vector<std::string> validate(const EmeaMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
