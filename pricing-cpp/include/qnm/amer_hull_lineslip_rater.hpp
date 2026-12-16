// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull lineslip inputs as supplied by the quoting front ends.
struct AmerHullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string remarks{};
    double rate_pct{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int priority{};
};

/// AmerHullLineslipRater extracts amer hull lineslip so finance can reconcile.
class AmerHullLineslipRater {
public:
    explicit AmerHullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullLineslipInput& in) const;
    double rateLevyByClass(const AmerHullLineslipInput& in) const;
    double rateCommissionByAge(const AmerHullLineslipInput& in) const;
    double rateBrokerageByAge(const AmerHullLineslipInput& in) const;
    double rateLoadingForPeril(const AmerHullLineslipInput& in) const;
    double rateReserveByRoute(const AmerHullLineslipInput& in) const;
    double rateLoading(const AmerHullLineslipInput& in) const;
    double rateBrokerage(const AmerHullLineslipInput& in) const;
    std::vector<std::string> validate(const AmerHullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
