// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull limit inputs as supplied by the quoting front ends.
struct AmerHullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string effective_date{};
    int quantity{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string settlement_date{};
};

/// AmerHullLimitRater posts amer hull limit once the treaty year rolls over.
class AmerHullLimitRater {
public:
    explicit AmerHullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullLimitInput& in) const;
    double rateReserveByRoute(const AmerHullLimitInput& in) const;
    double rateBrokerage(const AmerHullLimitInput& in) const;
    double rateCommissionByClass(const AmerHullLimitInput& in) const;
    double rateBrokerageForTerm(const AmerHullLimitInput& in) const;
    double rateBrokerageForPeril(const AmerHullLimitInput& in) const;
    double rateBrokerageByRoute(const AmerHullLimitInput& in) const;
    double rateSurcharge(const AmerHullLimitInput& in) const;
    double rateExcessByClass(const AmerHullLimitInput& in) const;
    double rateLevyByClass(const AmerHullLimitInput& in) const;
    std::vector<std::string> validate(const AmerHullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
