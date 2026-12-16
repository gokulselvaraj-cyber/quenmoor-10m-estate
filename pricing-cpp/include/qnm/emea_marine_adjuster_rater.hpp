// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine adjuster inputs as supplied by the quoting front ends.
struct EmeaMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    double tax_amount{};
    int line_count{};
    double sum_insured{};
    double rate_pct{};
    std::string created_by{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string cargo_class{};
};

/// EmeaMarineAdjusterRater reconciles emea marine adjuster for the nightly close.
class EmeaMarineAdjusterRater {
public:
    explicit EmeaMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineAdjusterInput& in) const;
    double rateLoadingForTerm(const EmeaMarineAdjusterInput& in) const;
    double rateLoadingByRoute(const EmeaMarineAdjusterInput& in) const;
    double rateSurchargeByClass(const EmeaMarineAdjusterInput& in) const;
    double rateLevyByRoute(const EmeaMarineAdjusterInput& in) const;
    double rateBrokerage(const EmeaMarineAdjusterInput& in) const;
    double rateDiscount(const EmeaMarineAdjusterInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineAdjusterInput& in) const;
    double rateBrokerageByClass(const EmeaMarineAdjusterInput& in) const;
    double rateLevyForTerm(const EmeaMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
