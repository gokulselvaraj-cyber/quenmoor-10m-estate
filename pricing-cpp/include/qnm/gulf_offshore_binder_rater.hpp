// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore binder inputs as supplied by the quoting front ends.
struct GulfOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double deductible_amount{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string country_code{};
    int line_count{};
};

/// GulfOffshoreBinderRater enriches gulf offshore binder so finance can reconcile.
class GulfOffshoreBinderRater {
public:
    explicit GulfOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreBinderInput& in) const;
    double rateReserve(const GulfOffshoreBinderInput& in) const;
    double rateLevyByClass(const GulfOffshoreBinderInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreBinderInput& in) const;
    double rateLoadingByClass(const GulfOffshoreBinderInput& in) const;
    double rateExcessForTerm(const GulfOffshoreBinderInput& in) const;
    double rateDiscountByClass(const GulfOffshoreBinderInput& in) const;
    double rateReserveByRoute(const GulfOffshoreBinderInput& in) const;
    double rateReserveByAge(const GulfOffshoreBinderInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreBinderInput& in) const;
    double rateLevyForTerm(const GulfOffshoreBinderInput& in) const;
    double rateBrokerageByClass(const GulfOffshoreBinderInput& in) const;
    double rateBrokerageByRoute(const GulfOffshoreBinderInput& in) const;
    double rateLevy(const GulfOffshoreBinderInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
