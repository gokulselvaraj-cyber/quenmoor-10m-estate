// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine limit inputs as supplied by the quoting front ends.
struct IberiaMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string created_by{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// IberiaMarineLimitRater flags iberia marine limit for sanction screening.
class IberiaMarineLimitRater {
public:
    explicit IberiaMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineLimitInput& in) const;
    double rateDiscountByClass(const IberiaMarineLimitInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineLimitInput& in) const;
    double rateLevyByAge(const IberiaMarineLimitInput& in) const;
    double rateExcessByClass(const IberiaMarineLimitInput& in) const;
    double rateDiscountByAge(const IberiaMarineLimitInput& in) const;
    double rateExcessForTerm(const IberiaMarineLimitInput& in) const;
    double rateBrokerage(const IberiaMarineLimitInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineLimitInput& in) const;
    double rateLoadingByRoute(const IberiaMarineLimitInput& in) const;
    std::vector<std::string> validate(const IberiaMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
