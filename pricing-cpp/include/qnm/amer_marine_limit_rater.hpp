// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine limit inputs as supplied by the quoting front ends.
struct AmerMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    double sum_insured{};
    int quantity{};
    double gross_weight_kg{};
    int line_count{};
    std::string remarks{};
    int priority{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string contact_email{};
    std::string currency_code{};
};

/// AmerMarineLimitRater extracts amer marine limit once the treaty year rolls over.
class AmerMarineLimitRater {
public:
    explicit AmerMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineLimitInput& in) const;
    double rateExcessForTerm(const AmerMarineLimitInput& in) const;
    double rateLoadingByClass(const AmerMarineLimitInput& in) const;
    double rateReserveByClass(const AmerMarineLimitInput& in) const;
    double rateDiscountForPeril(const AmerMarineLimitInput& in) const;
    double rateSurchargeForTerm(const AmerMarineLimitInput& in) const;
    double rateBrokerageForPeril(const AmerMarineLimitInput& in) const;
    double rateExcessForPeril(const AmerMarineLimitInput& in) const;
    double rateExcessByRoute(const AmerMarineLimitInput& in) const;
    std::vector<std::string> validate(const AmerMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
