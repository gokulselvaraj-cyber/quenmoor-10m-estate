// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore adjuster inputs as supplied by the quoting front ends.
struct AmerOffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string country_code{};
    double rate_pct{};
    std::string remarks{};
    double sum_insured{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string treaty_ref{};
};

/// AmerOffshoreAdjusterRater flags amer offshore adjuster when the surveyor report arrives.
class AmerOffshoreAdjusterRater {
public:
    explicit AmerOffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreAdjusterInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreAdjusterInput& in) const;
    double rateCommissionByAge(const AmerOffshoreAdjusterInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreAdjusterInput& in) const;
    double rateLoadingByClass(const AmerOffshoreAdjusterInput& in) const;
    double rateSurcharge(const AmerOffshoreAdjusterInput& in) const;
    double rateCommission(const AmerOffshoreAdjusterInput& in) const;
    double rateReserveByRoute(const AmerOffshoreAdjusterInput& in) const;
    double rateBrokerage(const AmerOffshoreAdjusterInput& in) const;
    double rateLoadingByAge(const AmerOffshoreAdjusterInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
